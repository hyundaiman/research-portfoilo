// gtpu_pass.c
// TC ingress eBPF: robust GTP-U inner IPv4/IPv6 locator + basic parse
//
// NOTE: this file was transcribed from pasted source with some comments
// written as bare "#text" instead of "// text" (which is not valid C
// outside a line-start preprocessor directive). Those have been
// converted to proper "//" comments below so the file compiles; no
// code logic was changed.
#include "vmlinux.h"
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_endian.h>

char LICENSE[] SEC("license") = "GPL";

#define TC_ACT_OK 0      // just let the packet pass through

#define ETH_HLEN 14      // Ethernet header size is 14 bytes
#define ETH_P_IP 0x0800  // Ethernet type for IPv4

#define IPPROTO_UDP 17
#define IPPROTO_TCP 6

#define GTPU_PORT 2152 // UDP port number
#define GTPU_G_PDU 0xff // actual data packet (G-PDU)
#define GTPU_EXT_PDU_SESSION 0x85 // PDU Session Container extension header

static __always_inline int need_len(struct __sk_buff *skb, int off, int sz) // skb: whole packet pointer, off: start offset to read, sz: size to read
{
    // Is there enough packet length to read?
    if (off < 0 || sz < 0) return 0; // negative offset would be nonsensical
    if (off + sz > (int)skb->len) return 0; // out of packet bounds -> return 0
    return 1;
}

static __always_inline int rd_u8(struct __sk_buff *skb, int off, __u8 *v) // read 1 byte from the packet: skb=packet, off=position, v=address to store the value
{
    return bpf_skb_load_bytes(skb, off, v, 1); // read 1 byte at offset `off` into `v`
}
static __always_inline int rd_be16(struct __sk_buff *skb, int off, __be16 *v) // be16 => big endian => 16 bits => 2 bytes
{
    return bpf_skb_load_bytes(skb, off, v, 2); // reading 2 bytes: used for port numbers, length fields, ethertype
}
static __always_inline int rd_be32(struct __sk_buff *skb, int off, __be32 *v)
{
    return bpf_skb_load_bytes(skb, off, v, 4); // 4 bytes: used for IPv4 addresses, TEID, other 32-bit fields
}

/* IPv4 header candidate validation (verifier-friendly) */
static __always_inline int looks_like_ipv4(struct __sk_buff *skb, int off) // does `off` look like the start of an IPv4 header? Not a hard guarantee, but likely if 1, unlikely if 0
{
    // vihl: holds the first byte of the IPv4 header (upper 4 bits = version, lower 4 bits = IHL)
    // proto: holds the IPv4 header's protocol field (UDP/TCP etc.)
    // tot_be: holds the total length field (2 bytes)
    __u8 vihl = 0, proto = 0;
    __be16 tot_be = 0;

    if (!need_len(skb, off, 20)) return 0; // IPv4 is at least 20 bytes, so check that first
    if (rd_u8(skb, off + 0, &vihl) < 0) return 0; // read the first byte of the IPv4 header

    __u8 ver = vihl >> 4; // ##### important ##### first byte of IPv4 header: upper 4 bits = version, lower 4 bits = IHL; shift right 4 to isolate version
    __u8 ihl = vihl & 0x0f; // keep only the lower 4 bits
    if (ver != 4) return 0; // not 4 -> not IPv4
    if (ihl < 5) return 0; // must be at least 5, since 5*4=20 is the minimum header length

    int ihl_bytes = ihl * 4; // IHL is in 4-byte units, so convert to actual byte count
    if (!need_len(skb, off, ihl_bytes)) return 0; // we already checked 20 bytes above; this checks up to the actual header length

    if (rd_be16(skb, off + 2, &tot_be) < 0) return 0; // offset 2-3 of the IPv4 header is total length; read it
    __u16 tot = bpf_ntohs(tot_be); // convert network byte order to CPU byte order so it's usable as a real number
    if (tot < ihl_bytes) return 0; // total length must be >= header length
    if (tot == 0) return 0; // total length of 0 makes no sense

    if (rd_u8(skb, off + 9, &proto) < 0) return 0; // offset 9 of the IPv4 header is the protocol field: 6=TCP, 17=UDP (the upper-layer protocol inside IPv4)
    if (proto == 0) return 0; // reserved value -> also reject if the protocol value looks off

    return 1;
}
// Summary: at offset `off`, check: 1) at least 20 bytes? 2) version byte == 4? 3) IHL >= 5?
// 4) enough bytes for the full header length? 5) total length / protocol values sane?

/* IPv6 candidate validation (simple) */
static __always_inline int looks_like_ipv6(struct __sk_buff *skb, int off) // IPv6-specific check
{
    __u8 b0 = 0; // variable holding the first byte
    if (!need_len(skb, off, 40)) return 0; // IPv6's base header is 40 bytes
    if (rd_u8(skb, off, &b0) < 0) return 0; // read the first byte
    return ((b0 >> 4) == 6); // is the upper 4 bits equal to 6?
}
// (Why is IPv6 checked so much more simply than IPv4? Left as a known simplification.)

// FOR CHANGE
static __always_inline int update_outer_udp_sport(struct __sk_buff *skb, int o_udp, // o_udp: start offset of the outer UDP header
                                                  __be16 old_sport_be, __be16 new_sport_be) // rewrite the outer UDP's source port to a new value, and fix up the checksum if needed
{
    if (bpf_skb_store_bytes(skb, o_udp + 0, &new_sport_be, // bytes 0-1 of the UDP header are the source port field; write the new value there
                            sizeof(new_sport_be), 0) < 0) // new_sport_be is 2 bytes, so only overwrite those 2 bytes; return -1 on failure
        return -1;

    __be16 csum = 0; // since we changed the src port, we may need to fix the checksum too -- but only if checksumming is actually in use
    if (bpf_skb_load_bytes(skb, o_udp + 6, &csum, sizeof(csum)) < 0) // skb: whole packet; read `sizeof(csum)` (2) bytes starting 6 bytes into the UDP header, into `csum`
        return -1;

    if (csum != 0) { // ######### if csum is nonzero, checksumming is in use, so fix up the checksum #########
        if (bpf_l4_csum_replace(skb, o_udp + 6, // incrementally recompute the checksum to reflect the old->new field change
                                old_sport_be, new_sport_be,
                                sizeof(__be16)) < 0) // failed to read/update
            return -1;
    }
    return 0;
}

SEC("tc") // section marker: this function attaches to the TC hook -- the kernel uses this to know which code to run in TC
int gtpu_parse(struct __sk_buff *skb) // GTP-U parsing entry point (inspect the packet that just arrived)
{
    /* mitigate non-linear skb access */
    bpf_skb_pull_data(skb, 512); // pull the first 512 bytes forward so they're easier to access -- eBPF packets can be fragmented/awkward to access otherwise

    /* Ethernet */
    if (!need_len(skb, 0, ETH_HLEN + 20)) // if the packet is too short, pass it through -- minimum 14+20=34 bytes
        return TC_ACT_OK;

    __be16 eth_type = 0; // holds whether this is IPv4 or IPv6
    if (rd_be16(skb, 12, &eth_type) < 0) // Ethernet header offset 12 holds 2 bytes: read into eth_type (header layout: 0-5 dst MAC, 6-11 src MAC, 12-13 ethertype)
        return TC_ACT_OK; // pass through on read failure
    if (eth_type != bpf_htons(ETH_P_IP)) // if the ethertype isn't IPv4, don't look further
        return TC_ACT_OK;

    /* Outer IPv4 */
    int o_ip = ETH_HLEN;
    __u8 vihl = 0;
    if (rd_u8(skb, o_ip, &vihl) < 0) // read the byte at packet offset 14 into vihl; pass through on failure
        return TC_ACT_OK;

    __u8 o_ver = vihl >> 4; // shift vihl right 4 bits to extract just the version, store in o_ver
    __u8 o_ihl = vihl & 0x0f; // keep only the lower 4 bits of vihl for IHL
    if (o_ver != 4) // not IPv4 -> pass through
        return TC_ACT_OK;

    int o_ihl_bytes = o_ihl * 4; // store the outer IP header length in bytes; the IHL value is in 4-byte units, so multiply by 4 to get the real byte count
    if (o_ihl_bytes < 20) // IPv4 must be at least 20 bytes
        return TC_ACT_OK;

    if (!need_len(skb, o_ip, o_ihl_bytes + 8)) // need_len: can we read that many bytes? -- from o_ip (outer IP start) through 8 bytes of the UDP header
        return TC_ACT_OK;

    __u8 o_proto = 0; // variable to hold the protocol
    rd_u8(skb, o_ip + 9, &o_proto); // rd_u8 reads 1 byte: store the byte 9 bytes past o_ip into o_proto -- the protocol field sits at offset 9 in the IPv4 header
    if (o_proto != IPPROTO_UDP) // if it's not UDP (17), don't bother -- just pass it through
        return TC_ACT_OK;
    // Summary so far: extracted version and IHL from vihl, confirmed IPv4, validated header length,
    // confirmed we can read the UDP header, and confirmed the outer IP protocol is UDP

    __be32 o_saddr = 0, o_daddr = 0; // o_saddr => outer source address, o_daddr => outer destination address
    rd_be32(skb, o_ip + 12, &o_saddr); // 12 bytes past the start of the outer IPv4 header
    rd_be32(skb, o_ip + 16, &o_daddr);
    // In the IPv4 header, the source IP address sits at bytes 12-15, and the destination IP address at bytes 16-19

    /* Outer UDP */
    int o_udp = o_ip + o_ihl_bytes; // UDP header start = outer IP header start + outer IP header length
    __be16 o_sport_be = 0, o_dport_be = 0; // _be16 => 2-byte big-endian value
    rd_be16(skb, o_udp + 0, &o_sport_be);
    rd_be16(skb, o_udp + 2, &o_dport_be); // bytes 2-3 of the UDP header are the destination port

    __u16 o_sport = bpf_ntohs(o_sport_be); // o_sport is the source port in a human-friendly order; bpf_ntohs converts it to CPU byte order
    __u16 o_dport = bpf_ntohs(o_dport_be);

    if (o_sport != GTPU_PORT && o_dport != GTPU_PORT) // if neither src nor dst is 2152, skip it
        return TC_ACT_OK;

    bpf_printk("GTP-U OUTER hit"); // found something that looks like a GTP-U outer packet
    bpf_printk("OUTER sport=%d dport=%d", o_sport, o_dport); // log the outer UDP's src/dst ports
    bpf_printk("OUTER sip=%x dip=%x", bpf_ntohl(o_saddr), bpf_ntohl(o_daddr)); // log the IPs in hex

    /* GTP base */
    int gtp = o_udp + 8; // GTP header starts 8 bytes after the start of the UDP header
    if (!need_len(skb, gtp, 8)) // if we can't read 8 bytes from the GTP start, pass through
        return TC_ACT_OK;

    __u8 flags = 0, msg = 0; // flags: holds GTP flags, msg: holds the GTP message type
    __be32 teid_be = 0;
    rd_u8(skb, gtp + 0, &flags);
    rd_u8(skb, gtp + 1, &msg);
    rd_be32(skb, gtp + 4, &teid_be); // TEID sits 4 bytes past the GTP header start

    if (msg != GTPU_G_PDU) // if msg isn't G-PDU, pass through
        return TC_ACT_OK;

    __u32 teid = bpf_ntohl(teid_be); // convert byte order
    bpf_printk("GTP TEID=0x%x", teid); // log the TEID value
    // Summary: computed the GTP start offset, checked we can read 8 bytes, read flags/message type/TEID,
    // confirmed it's G-PDU, converted TEID to a readable form and logged it

    /* optional fields */
    int base = gtp + 8; // 8 bytes past the GTP header is `base`
    __u8 E = (flags & 0x04) ? 1 : 0; // Extension Header present?
    __u8 S = (flags & 0x02) ? 1 : 0; // Sequence Number present?
    __u8 PN = (flags & 0x01) ? 1 : 0; // N-PDU Number present?
    // Checking bit-by-bit whether extra fields are appended inside the GTP flags.
    // ★★★★★★★★★ If any one of these is set, the GTP header becomes 12 bytes. ★★★★★★★★★★★★

    __u8 next_ext = 0;
    int p = base; // variable holding the current read position

    if (E || S || PN) { // if any one of these is set
        if (!need_len(skb, p, 4)) // can we read 4 more bytes?
            return TC_ACT_OK;
        rd_u8(skb, p + 3, &next_ext); // the last of those 4 extra bytes is the "next extension header type" -- read it into next_ext
        p += 4;
    }
    // base = position right after the base GTP header ends. Extracted E/S/PN bits from flags;
    // if any is set, checked for 4 extra bytes, read next_ext from the last of those bytes, and advanced p by 4.

    /* QFI (logged when present, kept separate from the inner-header search) */
    __u8 qfi = 0;
    if (E && next_ext == GTPU_EXT_PDU_SESSION) { // if E is set and matches the PDU Session extension type
        __u8 len_units = 0; // create a variable to hold the QFI
        rd_u8(skb, p, &len_units); // store the length field (1 byte) here; the actual extension header content follows
        int content = p + 1; // variable holding the start of the actual content
        int bytes = (int)len_units * 4; // len_units is in 4-byte units; convert to an actual byte count and store in `bytes`

        if (len_units > 0 && len_units <= 8 && need_len(skb, content, bytes)) { // if the length value is between 1 and 8, and that many bytes actually exist in the packet
            if (bytes >= 2) { // the extension header content needs to be at least 2 bytes
                __u8 q = 0;
                rd_u8(skb, content + 1, &q); // read the second byte of the extension header content into q
                qfi = q & 0x3f; // keep only the lower 6 bits of q as the QFI
                bpf_printk("GTP QFI=%d", qfi); // log the extracted QFI value
            }
        }
    }
    // content = start of the actual extension header content, bytes = length in bytes.
    // Checked the length is valid, that content is at least 2 bytes, read 1 byte at a specific offset,
    // and kept only the lower 6 bits of that value as the QFI.

    /* ===== Key point: scan for the inner header broadly starting from base(=gtp+8), not from p ===== */
    int scan_base = base; // base => the position right after the 8-byte base GTP header ends
    bpf_printk("DBG after GTP p=%d", p); // bpf_printk => logging function; print the value of p -- a debug log to see how far GTP parsing got

    int inner = -1; // variable to hold the inner IP header start position

#pragma unroll
    for (int i = 0; i < 64; i++) { // 64 * 4 = 256 bytes -> scan this many bytes
        int off = scan_base + (i * 4); // move forward 4 bytes at a time from the start position
        if (!need_len(skb, off, 20)) // can we read up to 20 bytes here? (minimum IPv4 header size)
            break;

        if (looks_like_ipv4(skb, off)) { // if it looks like IPv4
            inner = off; // record this offset as the inner IP start
            break;
        }
        if (looks_like_ipv6(skb, off)) { // IPv6
            inner = off;
            break;
        }
    }

    if (inner < 0) { // if we never found the inner IP start
        __u8 b0=0,b1=0,b2=0,b3=0; // 4 variables to hold bytes for debugging
        if (need_len(skb, p, 4)) { // can we read 4 bytes starting at p?
            rd_u8(skb, p+0, &b0); // read 1 byte at the current position p into b0
            rd_u8(skb, p+1, &b1);
            rd_u8(skb, p+2, &b2);
            rd_u8(skb, p+3, &b3);
        }
        bpf_printk("INNER scan fail p=%d", p); // inner IP scan failed -- log the current value of p
        bpf_printk("INNER scan fail bytes=%x %x", b0, b1); // log the first two bytes around the failure point in hex
        bpf_printk("INNER scan fail bytes=%x %x", b2, b3);
        return TC_ACT_OK;
    }

    /* INNER start */
    __u8 first = 0;
    rd_u8(skb, inner, &first); // create a 1-byte variable to hold the first byte at the inner start
    bpf_printk("INNER firstbyte=0x%x", first);

    __u8 in_ver = first >> 4; // upper 4 bits of the IP header = version

    if (in_ver == 4) { // if version is 4
        __u8 in_ihl = first & 0x0f; // keep the lower 4 bits and store as IHL
        int in_hlen = (int)in_ihl * 4; // convert from 4-byte units
        if (in_hlen < 20) return TC_ACT_OK; // discard if header length < 20 bytes
        if (!need_len(skb, inner, in_hlen)) return TC_ACT_OK;

        __u8 in_proto = 0;
        rd_u8(skb, inner + 9, &in_proto); // it's 9 bytes past the start

        __be32 in_s = 0, in_d = 0; // hold source/destination
        rd_be32(skb, inner + 12, &in_s);
        rd_be32(skb, inner + 16, &in_d);

        bpf_printk("INNER sip=%x dip=%x", bpf_ntohl(in_s), bpf_ntohl(in_d)); // print the stored values
        bpf_printk("INNER proto=%d qfi=%d", in_proto, qfi);

        int l4 = inner + in_hlen; // l4 => variable holding the inner L4 header start = inner IP start + inner IP header length; the L4 header follows the IP header
        __be16 sp = 0;
        __be16 dp = 0;

        if (in_proto == IPPROTO_UDP) { // if the protocol value read is 17
            if (!need_len(skb, l4, 8)) return TC_ACT_OK; // can we read 8 bytes from l4?
            rd_be16(skb, l4+0, &sp);
            rd_be16(skb, l4+2, &dp);
            bpf_printk("INNER UDP sport=%d dport=%d", bpf_ntohs(sp), bpf_ntohs(dp)); // done for the UDP case
        } else if (in_proto == IPPROTO_TCP) {
            if (!need_len(skb, l4, 4)) return TC_ACT_OK; // for TCP, 4 bytes is enough to check
            rd_be16(skb, l4+0, &sp);
            rd_be16(skb, l4+2, &dp);
            bpf_printk("INNER TCP sport=%d dport=%d", bpf_ntohs(sp), bpf_ntohs(dp));
        } else {
            bpf_printk("INNER L4 proto=%d", in_proto); // if it's neither, just log what the protocol is
        }

        // Update example: if the inner header is IPv4, rewrite the outer UDP src port based on QFI
        __be16 new_outer_sport = sp;  // policy: just reuse the inner source port as-is

        if (update_outer_udp_sport(skb, o_udp,
                               o_sport_be,
                               new_outer_sport) == 0) {

            bpf_printk("OUTER sport changed: %d -> %d", // log what it changed to
                    bpf_ntohs(o_sport_be),
                    bpf_ntohs(new_outer_sport));

            o_sport_be = new_outer_sport;
        } else {
            bpf_printk("OUTER sport change failed"); // update failed
        }

    } else if (in_ver == 6) {
        bpf_printk("INNER is IPv6 qfi=%d", qfi); // if it's IPv6, note that and log the QFI too
        // IPv6 src/dst could be added here if needed
    } else {
        bpf_printk("INNER ver unexpected=%d", in_ver);
    }

    return TC_ACT_OK;
}
