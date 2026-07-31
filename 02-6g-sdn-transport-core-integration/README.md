# Design and Implementation of 6G Mobile Network Architecture for SDN-based Transport Network Integration

- **Authors**: Daehyeon Nam\*, Eungsu Kim, Hyojun Jo, Subin Moon, Yongjin Jo, Hyeongjun Jeon, Jaewook Lee (corresponding author)
- **Affiliation**: Department of Information and Communication Engineering, Pukyong National University
- **Venue**: Undergraduate Paper Competition (Winter)
- **Funding**: NRF Korea Grant funded by MSIT (No. RS-2025-00558169)

## Overview

To address the demand for more advanced transport networks in the 5G-Advanced/6G era, this paper designs and implements a testbed that integrates the 5G core network (Open5GS) with an SDN-based transport network (ONOS, Mininet) using GTP tunneling and OpenFlow-based path control.

## Testbed Configuration

Extends [Paper 1 (ICOIN)](../01-icoin-converged-transport-core-testbed)'s 3-VM transport-core separation into a 5-VM-scale testbed.

- 5 VMs on Ubuntu 20.04 + VirtualBox 7.0
- VM1/VM2: UERANSIM-based UE/gNB
- VM3: L3 router + Mininet network emulator (connecting the UE/gNB segment to the Core segment)
- VM4: Open5GS-based 5G core
- VM5: ONOS controller + Mininet-based diamond-shaped backhaul topology (4 switches)

Data flows from UE → gNB → emulator → 5G core UPF, encapsulated in a GTP tunnel; the tunnel terminates at the UPF's ogstun interface, then the packet is forwarded through the SDN backhaul to its destination.

## Key Results

- Verified normal operation with UE registration, PDU session establishment, and end-to-end ping tests (no packet loss)
- Confirmed GTP-U encapsulated packets on the N3 segment (gNB-UPF) and tunnel termination at the UPF's ogstun interface at the packet level, using Wireshark
- Demonstrated the feasibility of a 5G core-transport network integration structure using only open-source software

## Future Work

Integration with commercial 5G equipment, scaling to larger network environments, and transport-network-state-based dynamic path optimization — this line continues in [Paper 3 (Summer)](../03-service-aware-dynamic-path-control) with service-aware dynamic path control.

## Files

- [`paper/paper.pdf`](./paper/paper.pdf) — original paper
- [`figures/`](./figures) — testbed configuration diagram, ONOS backhaul topology, ping verification results, GTP packet analysis results, etc.
