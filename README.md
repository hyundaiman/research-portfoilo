# Daehyeon Nam — SDN / 5G·6G Network Research Portfolio

A collection of 4 papers on SDN-based 5G/6G core-transport network integration and intelligent path control, carried out at ION Lab (advisor: Prof. Jaewook Lee), Dept. of Information and Communication Engineering, Pukyong National University.

## Papers (in research timeline order)

| # | Paper | Venue | Author order | Folder |
|---|-------|-------|---------------|--------|
| 1 | Implementation of a Converged Transport and Core Network Testbed for 6G | ICOIN 2026 | 2nd author | [`01-icoin-converged-transport-core-testbed`](./01-icoin-converged-transport-core-testbed) |
| 2 | Design and Implementation of 6G Mobile Network Architecture for SDN-based Transport Network Integration | Undergraduate Paper Competition (Winter) | 1st author | [`02-6g-sdn-transport-core-integration`](./02-6g-sdn-transport-core-integration) |
| 3 | Implementation of Service-Aware Dynamic Path Control in SDN-based Backhaul Networks | Undergraduate Paper Competition (Summer) / KICS | 1st author | [`03-service-aware-dynamic-path-control`](./03-service-aware-dynamic-path-control) |
| 4 | Implementation of Seamless Path Control Using LLM Natural Language Interface in SDN-based Smart Factory Networks | 2026 KIEE ICT Undergraduate Paper Competition | 1st author | [`04-llm-smart-factory-seamless-path-control`](./04-llm-smart-factory-seamless-path-control) |

## Research Flow

The four papers form a single continuous research thread, from paper 1 through paper 4.

1. **[ICOIN]** Clearly separates access–transport–core networks across 3 VMs, enforcing all traffic through the transport network (enforced path). Validated the converged transport-core testbed structure at an international conference.
2. **[Winter]** Extends this structure to 5 VMs, integrating the 5G core (Open5GS) with the SDN transport network (ONOS/Mininet) via GTP tunneling.
3. **[Summer]** Adds service awareness (port-based) to the same testbed, prioritizing VIP traffic and implementing seamless (Make-Before-Break) path switching.
4. **[ICT]** Combines path control with an LLM (Llama 3.1 8B, Groq API) natural language interface, letting non-expert users control smart factory network paths with plain-language commands.

## Folder Structure

Each paper folder follows this layout:

```
0X-paper-name/
├── paper/       # Original paper PDF
├── figures/     # Figures/screenshots extracted from the paper
├── code/        # Implementation code (in progress)
└── README.md    # Summary, authors, key results
```

> `code/` currently contains what's been organized so far — actual implementation code (Open5GS/UERANSIM/ONOS/Mininet configs, LLM agent scripts, etc.) is still being added.

## Common Tech Stack

Open5GS, UERANSIM, ONOS, Mininet, OpenFlow, GTP tunneling, tcpdump/BPF, Groq API (Llama 3.1 8B), Python

## Ongoing Research (Unpublished)

| Research | Description | Folder |
|----------|--------------|--------|
| TNT (Transport Network Translator) | eBPF-based QFI extraction from GTP-U packets; testing SDN-integrated extended scenarios | [`future-research/tnt-qfi-extraction`](./future-research/tnt-qfi-extraction) |

## Background Research

| Topic | Description | Folder |
|-------|--------------|--------|
| Emu5GNet | Exploratory reading on an existing open-source 5G/SDN/edge-computing emulation framework (not the author's own testbed) | [`background-research/emu5gnet`](./background-research/emu5gnet) |

## Funding

This research was supported by the National Research Foundation of Korea (NRF), funded by the Korean government (MSIT) (No. RS-2025-00558169).
The ICOIN paper was also supported by IITP (No. RS-2023-00225468).
