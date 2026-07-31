# Implementation of Service-Aware Dynamic Path Control in SDN-based Backhaul Networks

- **Authors**: Daehyeon Nam\*, Eungsu Kim, Hyojun Jo, Subin Moon, Hyeongjun Jeon, Jaewook Lee (corresponding author)
- **Affiliation**: Department of Information and Communication Engineering, Pukyong National University
- **Venue**: Undergraduate Paper Competition (Summer) / KICS
- **Funding**: NRF Korea Grant funded by MSIT (No. RS-2025-00558169)

## Overview

Extends the testbed built in [Paper 2 (Winter)](../02-6g-sdn-transport-core-integration) with a dynamic path control system that differentiates traffic handling by service type. Uses tcpdump/BPF to detect SYN packets' destination port to identify services, then dynamically installs OpenFlow flow rules on ONOS.

## System Architecture (Monitor → Decide → Control)

1. **Monitor**: Captures only SYN packets with a BPF filter on the Core VM's ogstun interface, classifying traffic as VIP (port 5000) or regular by destination port
2. **Decide**: Determines the optimal path based on ONOS REST API statistics — VIP traffic always gets the shortest path (s2, priority 65000); regular traffic adaptively reroutes to the bypass path (s3) once VIP is detected
3. **Control**: ONOS installs flow rules within tens of milliseconds via FLOW_MOD messages

## Key Technique: Seamless (Make-Before-Break) Path Switching

When VIP traffic appears, a 4-step process switches paths with no packet loss, completing in about 200ms:
1. Install a new flow rule (priority 60000) on the new path (s3) first
2. Wait 100ms and confirm FLOW_MOD propagation
3. Delete the existing flow (priority 50000) on the old path (s2)
4. Refresh the OVS kernel cache

## Key Results

- Verified complete path separation: VIP traffic is immediately steered to s2 (shortest path), and regular traffic automatically switches to s3 (bypass path) once VIP is detected
- Across a 3-phase experiment (regular traffic only → VIP appears → migration completes), confirmed the switch succeeds with no packet loss or connection drops
- Demonstrated that service-priority-based differentiated path control is achievable purely in software, with no need for additional physical infrastructure

## Future Work

Real-time congestion-based multi-path load balancing, GTP-U QFI-based service classification, and ML-based predictive control — this line continues in [Paper 4 (ICT)](../04-llm-smart-factory-seamless-path-control) with an LLM natural language interface.

## Files

- [`paper/paper.pdf`](./paper/paper.pdf) — original paper
- [`figures/`](./figures) — experimental setup diagram, RTT results graph, path-switch logs, etc.
