# TNT (Transport Network Translator) — eBPF-based QFI Extraction (Ongoing)

> **Status: unpublished / ongoing individual research.** A follow-on research thread, separate from the 4 completed papers.

## Overview

An experiment applying the UPF Proxy (`upf_proxy.c`) as an eBPF/TC filter on network interfaces, to **extract the QFI (QoS Flow Identifier)** from the outer header of GTP-U packets exchanged between the gNB (UERANSIM) and UPF (Open5GS). This is the implementation step for the "GTP-U QFI-based service classification" future work mentioned in [Paper 3 (Summer)](../../03-service-aware-dynamic-path-control).

## Two Scenarios

1. **Basic scenario** (no SDN): `UERANSIM ↔ TNT ↔ Open5GS` — a single TNT applies eBPF filters on both interfaces to extract QFI
2. **Extended scenario** (with SDN): `UERANSIM → TNT1 → Mininet(ONOS) → TNT2 → Open5GS` — splits into TNT1 (uplink) and TNT2 (downlink), with an SDN transport network (ONOS-Mininet) in between. The eventual goal is QFI-based routing on ONOS using the outer transport-layer port.

## Verified So Far

- Confirmed via `trace_pipe` that the eBPF TC filter intercepts GTP-U packets in real time and logs both outer/inner headers and the QFI
- Example: `GTP: TEID=0x791c QFI=1` — successfully extracted QFI from a ping from UE (10.45.0.x) to the internet (8.8.8.8)

## Files

- [`code/src/gtpu_pass.c`](./code/src/gtpu_pass.c) — the actual eBPF/TC source: parses the outer GTP-U header, extracts TEID/QFI, locates the inner IPv4/IPv6 header, and rewrites the outer UDP source port based on policy
- [`code/scripts/`](./code/scripts) — eBPF toolchain install, compile/apply, verification commands, extended-scenario netplan configuration
- [`code/slides/`](./code/slides) — original slides (environment diagrams, per-VM configuration screenshots)

## Not Yet Included

- Code for actually installing QFI/port-based routing rules on ONOS (planned, not yet implemented)
