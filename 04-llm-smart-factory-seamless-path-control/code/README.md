# Code (ICT Paper)

Implementation for the 5-switch radial topology (`s1 -> {s2,s3,s4} -> s5`), the priority-based greedy scheduler, and the LLM natural language interface.

## Contents

| File | Description |
|------|--------------|
| [`scripts/install_flows_v2.sh`](./scripts/install_flows_v2.sh) | Installs base ARP + IPv4 OpenFlow rules on ONOS for the 5-switch topology (s1-s5) |
| [`scripts/flow_manager.py`](./scripts/flow_manager.py) | `wipe`/`check` utility for clearing or inspecting flows on s1-s5 |
| [`scripts/factory_modes.py`](./scripts/factory_modes.py) | Traffic-type and per-mode (production/qc/night) latency/bandwidth/priority requirement definitions — matches Table 1 in the paper |
| [`scripts/llm_intent_parser.py`](./scripts/llm_intent_parser.py) | LLM (Llama 3.1 8B via Groq API) natural language command parsing, with ONOS state-aware status queries and human-in-the-loop approval before applying a mode switch |
| [`scripts/dynamic_mode_graph.py`](./scripts/dynamic_mode_graph.py) | Real-time bandwidth graph (matplotlib) that detects the active mode from ONOS flow state and plots live per-service bandwidth — matches Table 2 (path bandwidth/delay) in the paper |
| [`scripts/monitor_traffic.py`](./scripts/monitor_traffic.py) | Console-based real-time tcpdump monitor across s2/s3/s4 |
| [`scripts/monitor_traffic_log.py`](./scripts/monitor_traffic_log.py) | Same as above, plus periodic JSON logging to disk |
| [`scripts/main_demo.py`](./scripts/main_demo.py) | Main entry point tying everything together: parses a mode via the LLM (or takes one as a CLI arg), computes a path allocation, installs base + per-mode flows |

## Not Yet Included

- **`traffic_monitor_shared.py`** — `dynamic_mode_graph.py` imports `traffic_bps`, `start_monitoring`, and `lock` from this module, but it wasn't provided. It's the shared tcpdump-based bandwidth sampler feeding the graph; add it if you still have it.
- **`knapsack_scheduler.py`** — `main_demo.py` imports `knapsack_schedule`, `install_flow`, `print_results`, and `PATHS` from this module (the actual greedy/knapsack path-allocation logic described in the paper). Not included yet — add it if you still have it.
- **Naming mismatch**: `main_demo.py` imports `parse_intent` from a module called `llm_controller`, but this repo's file is named `llm_intent_parser.py`. Either rename that file to `llm_controller.py` or update the import in `main_demo.py`.
- **Priority-based greedy scheduling / seamless (Make-Before-Break) migration logic itself** — likely lives inside the missing `knapsack_scheduler.py`.
