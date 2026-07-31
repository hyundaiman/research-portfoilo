# Implementation of a Converged Transport and Core Network Testbed for 6G

- **Authors**: Hyeongjun Jeon (1st author), **Daehyeon Nam (2nd author)**, Eungsu Kim, Sanghui Lee, Jaewook Lee (corresponding author)
- **Affiliation**: Department of Information and Communication Engineering / Department of Intelligent Robot Engineering, Pukyong National University
- **Venue**: ICOIN 2026 (international conference)
- **Funding**: NRF Korea Grant funded by MSIT (No. RS-2025-00558169), IITP Grant funded by MSIT (No. RS-2023-00225468)

## Overview

A 6G transport-core converged testbed that clearly separates the access network (UE/RAN), transport network, and core network into 3 VMs, with all traffic forced through the transport network (enforced path). The paper points out that existing 5G cores only manage logical paths like GTP tunnels and fail to account for the physical characteristics of the transport network, and proposes a structure that links the transport network controller with core network control functions.

## Testbed Configuration

- **App1**: UE/RAN emulation (connected to intnet1)
- **Mininet VM**: transport network domain — Open vSwitch s1/s2 + router r1 (the single L3 gateway separating the two L2 domains)
- **App2**: Open5GS-based 5G core (connected to intnet2)
- App1/App2 are isolated on separate NAT networks (NAT1/NAT2); all traffic is routed only through r1

## Key Results

- Confirmed via traceroute that the App1→App2 path is forced through s1 → r1 → s2
- Verified successful end-to-end delivery and measured baseline RTT with ICMP ping
- Built a reproducible testbed for validating transport-core interworking using only Open5GS + UERANSIM + Mininet

## Future Work

Plans to enable control-message exchange between the Open5GS core control functions and the Mininet-based transport network controller, to dynamically optimize the data plane based on transport network conditions.

## Files

- [`paper/paper.pdf`](./paper/paper.pdf) — original paper
- [`figures/`](./figures) — testbed topology, traceroute/ping results
