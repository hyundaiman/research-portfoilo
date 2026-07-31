# VM Configuration and IP Address Table

This is the actual 5-VM testbed configuration for this paper (Winter), based on Figure 1 of `paper/paper.pdf`.

| VM | Role | Software | IP / Interface |
|----|------|----------|-----------------|
| VM1 | UE | UERANSIM | 10.56.0.11 |
| VM2 | gNB | UERANSIM | 10.56.0.10 |
| VM3 | L3 router + network emulator | Mininet | 10.56.0.254 (UE/gNB segment), 10.57.0.254 (Core segment) |
| VM4 | 5G Core | Open5GS | 10.57.0.10 |
| VM5 | SDN backhaul controller + topology | ONOS + Mininet | 10.57.0.11:6653 (ONOS), 10.58.0.254 (destination network gateway) |

**Subnets**: 10.56.0.0/24 (UE/gNB segment) — 10.57.0.0/24 (Core segment) — 10.58.0.0/24 (SDN backhaul destination)

**Static routing**: IP forwarding enabled on VM3 and VM5. Routes between the 10.56.0.0/24, 10.57.0.0/24, and 10.58.0.0/24 subnets are statically configured on each VM.

**ONOS Web UI**: `http://10.57.0.11:8181/onos/ui` (account: onos/rocks)

---

> The install commands in `scripts/` are from the learning/practice stage (Node#1/Node#2, IP 192.168.19.x). The actual paper architecture uses the IP scheme above (10.56/57/58.x) — the Open5GS/UERANSIM install procedure itself is the same, just swap in the IPs from the table above.
