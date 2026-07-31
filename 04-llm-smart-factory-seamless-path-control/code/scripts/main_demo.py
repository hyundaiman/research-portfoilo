#!/usr/bin/env python3
"""
Smart factory Private 5G network control demo

NOTE: this script imports two modules not yet included in this repo:
  - `llm_controller` (parse_intent) — this repo currently has
    `llm_intent_parser.py` with the same `parse_intent` function; the
    import name here doesn't match, so either rename that file to
    `llm_controller.py` or update the import below.
  - `knapsack_scheduler` (knapsack_schedule, install_flow, print_results,
    PATHS) — the actual greedy/knapsack path-allocation logic described
    in the paper isn't included yet. Add it if you still have it.
"""

import sys
import subprocess
from factory_modes import get_mode_requirements, print_mode_info, TRAFFIC_TYPES
from llm_controller import parse_intent
from knapsack_scheduler import knapsack_schedule, install_flow, print_results, PATHS

def install_base_flows():
    """Install the base ARP/IPv4 flows"""
    print("[Step 2] Installing base flows...")

    result = subprocess.run(
        ["bash", "install_flows_v2.sh"],
        capture_output=True,
        text=True
    )

    if result.returncode == 0:
        print("[Base] Base flow install complete\n")
        return True
    else:
        print(f"[Error] Base flow install failed")
        return False

def apply_mode(mode_name):
    """
    Apply a mode: LLM parsing -> allocation computation -> flow install
    """

    print(f"\n{'#'*60}")
    print(f"  Applying mode: {mode_name.upper()}")
    print(f"{'#'*60}\n")

    # 1. Print mode info
    print_mode_info(mode_name)

    # 2. Get traffic requirements
    requirements = get_mode_requirements(mode_name)

    # 3. Run the knapsack algorithm
    print("[Step 1] Computing optimal paths with the knapsack algorithm...\n")
    assignment, remaining_bw, unassigned = knapsack_schedule(requirements, PATHS)

    # Print results
    print_results(requirements, assignment, remaining_bw)

    if unassigned:
        print(f"\n  Unassigned traffic: {unassigned}")

    print("\n[Step 1] Allocation computation complete\n")

    # 4. Install base flows
    if not install_base_flows():
        return False

    # 5. Install per-mode flows
    print("[Step 3] Installing mode-specific flow rules...")

    success_count = 0
    for port, path in assignment.items():
        out_port = PATHS[path]["port"]
        traffic_name = TRAFFIC_TYPES.get(port, str(port))

        if install_flow(port, out_port):
            print(f"  [OK] {traffic_name} (port {port}) -> {path} (out_port {out_port})")
            success_count += 1
        else:
            print(f"  [FAIL] {traffic_name} (port {port}) install failed")

    print(f"\n{'='*60}")
    print(f"  {mode_name.upper()} mode applied! ({success_count}/{len(assignment)} flows installed)")
    print(f"{'='*60}\n")

    return True

def interactive_mode():
    """Interactive mode"""
    print("\n" + "="*60)
    print("  Smart Factory Private 5G Network Control System")
    print("="*60)
    print("\nAvailable commands:")
    print("  - 'production mode', 'start AGVs', 'begin manufacturing'")
    print("  - 'quality check', 'vision inspection', 'QC mode'")
    print("  - 'night mode', 'power saving', 'minimal operation'")
    print("  - 'quit' or 'exit' to stop\n")

    while True:
        try:
            user_input = input("> ").strip()

            if not user_input:
                continue

            if user_input.lower() in ['quit', 'exit', 'q']:
                print("\nShutting down")
                break

            # Parse intent with the LLM
            mode = parse_intent(user_input)

            # Apply the mode
            apply_mode(mode)

        except KeyboardInterrupt:
            print("\n\nShutting down")
            break
        except Exception as e:
            print(f"\n[Error] {e}\n")

def main():
    if len(sys.argv) > 1:
        # Mode given directly as a command-line argument
        mode = sys.argv[1]
        if mode in ["production", "qc", "night"]:
            apply_mode(mode)
        else:
            print(f"[Error] Unknown mode: {mode}")
            print("Usage: python3 main_demo.py [production|qc|night]")
    else:
        # Interactive mode
        interactive_mode()

if __name__ == "__main__":
    main()
