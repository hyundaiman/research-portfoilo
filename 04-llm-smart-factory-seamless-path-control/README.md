# Implementation of Seamless Path Control Using LLM Natural Language Interface in SDN-based Smart Factory Networks

- **Authors**: Daehyeon Nam\*, Eungsu Kim, Hyojun Jo, Subin Moon, Jaewook Lee (corresponding author)
- **Affiliation**: Dept. of Information and Communication Engineering, Pukyong National University
- **Venue**: 2026 KIEE ICT Undergraduate Paper Competition (June 29)
- **Funding**: NRF Korea Grant funded by MSIT (No. RS-2025-00558169)

## Overview

Extends [Paper 3 (Summer)](../03-service-aware-dynamic-path-control)'s service-aware seamless path control with an LLM natural language interface, letting non-expert users control SDN network path policy in a smart factory using plain-language commands.

## System Architecture (3 Layers)

1. **LLM Agent**: Llama 3.1 8B via Groq API — analyzes the user's natural language command plus real-time network state to output an operating mode (production/qc/night) as JSON; applied after user approval
2. **SDN Control Plane**: priority-based greedy scheduling — if latency requirement < 5ms, allocate to the low-latency path (s2) first; if ≥ 5ms, allocate to the high-bandwidth path (s4) first; falls back to s3 if bandwidth is insufficient
3. **Data Plane**: Mininet-based 5-switch, 3-path radial topology (s1 → {s2,s3,s4} → s5)

## Operating Modes

- **production**: prioritizes low-latency AGV/robot control (s2)
- **qc**: prioritizes high-bandwidth vision inspection (s4)
- **night**: minimal night-time operation

## Key Technique: Seamless Path Switching

Installs a new flow rule at priority 60000 on the new path first, then deletes the old rule after a 200ms wait — while both rules coexist, traffic continues without interruption.

## Key Results

- Confirmed via real-time bandwidth measurement that, after applying production mode, AGV (~10Mbps), robot (~15Mbps), vision (~40Mbps), and IoT (~5Mbps) traffic were stably redistributed close to their required bandwidths
- Verified with tcpdump measurements that during the production → qc mode switch, AGV traffic moved from s2 to s4 while robot traffic continued uninterrupted on s2
- Confirmed no packet loss throughout all 3 operating-mode transitions

## Files

- [`paper/paper.pdf`](./paper/paper.pdf) — original paper
- [`figures/`](./figures) — network topology, system output screens, bandwidth measurement results, seamless-switch verification graphs
