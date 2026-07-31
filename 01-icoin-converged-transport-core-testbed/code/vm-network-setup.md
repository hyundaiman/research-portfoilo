# VM Network Setup (App1 / App2 / Mininet VM)

Reconstructed from the build-log slides (`slides/`). This is the enforced-path structure described in the paper: `App1 → s1 → r1 → s2 → App2`.

## VirtualBox Adapter Configuration

| VM | Adapter 1 | Adapter 2 | Adapter 3 |
|----|-----------|-----------|-----------|
| App1 | NAT | Internal Network: `intnet1` (Promiscuous: Allow All, Cable connected) | — |
| App2 | NAT | Internal Network: `intnet2` (Promiscuous: Allow All, Cable connected) | — |
| Mininet VM | NAT | Internal Network: `intnet1` | Internal Network: `intnet2` |

## IP Addressing (final, matches the paper)

| Host | Interface | IP |
|------|-----------|-----|
| App1 | enp0s8 | 10.56.0.10/24 |
| App2 | enp0s8 | 10.57.0.10/24 |
| Mininet VM — s1/r1-eth0 | (transport-side) | 10.56.0.254/24 |
| Mininet VM — s2/r1-eth1 | (transport-side) | 10.57.0.254/24 |

An earlier build iteration used a different addressing scheme (App1: 192.168.58.101/24, App2: 192.168.59.102/24, host adapters 192.168.58.1/24 and 192.168.59.1/24) before settling on the 10.56/57.x scheme above — see the slides for that earlier iteration if useful for context.

## App1 / App2 Setup

```bash
# Set the host's own address (example for App1)
ip addr add 10.56.0.10/24 dev enp0s8

# Route traffic destined for the other App's subnet through the Mininet VM's transport interface
ip route add 10.57.0.0/24 via 10.56.0.254
```
(Mirror this on App2, routing 10.56.0.0/24 via 10.57.0.254.)

## Mininet VM: Virtual Router (r1) Approach

The core idea: create a single virtual host `r1` inside Mininet and turn it into a router — a small "server room" (r1) inside the "data center" that is the Mininet VM, mediating all communication between App1 and App2.

1. Enable IP forwarding on the Mininet VM host
2. Create OVS bridges (`s1`, `s2`) bound to the physical NICs facing intnet1/intnet2 respectively (`ovs-vsctl add-br`, `add-port`)
3. Set both bridges to `fail-mode standalone` and clear/re-add a default flow (`ovs-ofctl del-flows`, `add-flow "priority=0,actions=normal"`) so they behave as plain L2 switches without an external controller
4. In the Mininet Python script (`mn_env.py`), build a topology with `s1`/`s2` as OVS switches and `h1`/`h2` as hosts, attach the physical NICs as Mininet `Intf` objects, and run standalone (no external SDN controller)
5. Result: `App1 → s1 → r1 → s2 → App2`, with r1 acting as the single L3 gateway between the two L2 domains — this is exactly Fig. 1 in the paper

See `slides/` for the actual script screenshots (`setup_mininet.sh`, `mn_env.py`) — transcribe them here if you still have the source files.
