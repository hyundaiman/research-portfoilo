#!/bin/bash
# Verify the TNT filter is working
# (1) Generate traffic from the UE
#    ping -I uesimtun0 8.8.8.8
#
# (2) Confirm packet passage (on the Mininet/TNT VM as needed)
sudo tcpdump -ni any host <TNT_or_peer_VM_IP>
sudo tcpdump -ni enp0s8 udp port 2152 -v   # capture on GTP-U port (2152)

# (3) Check QFI in the TNT VM's trace_pipe log
sudo cat /sys/kernel/debug/tracing/trace_pipe

# Expected log format:
# [Uplink]  UERANSIM -> Open5GS
#   OUTER: sip=10.52.0.10  dip=10.54.0.20  sport=2152  dport=2152
#   GTP:   TEID=0x791c  QFI=1
#   INNER: sip=10.45.0.4  dip=8.8.8.8  proto=ICMP(1)
#
# [Downlink]  Open5GS -> UERANSIM
#   OUTER: sip=10.54.0.20  dip=10.52.0.10  sport=2152  dport=2152
#   GTP:   TEID=0x3  QFI=1
#   INNER: sip=8.8.8.8  dip=10.45.0.4  proto=ICMP(1)
