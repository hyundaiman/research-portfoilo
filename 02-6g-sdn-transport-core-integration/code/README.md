# Code & Configuration (Winter Paper)

Configuration and commands used to build this paper's 5-VM testbed (UE/gNB via UERANSIM, Core via Open5GS, SDN backhaul via ONOS/Mininet).

## Contents

| File | Description |
|------|--------------|
| [`vm-ip-config.md`](./vm-ip-config.md) | VM roles and IP address table for the actual paper architecture |
| [`scripts/01-node1-5gcore-netplan.sh`](./scripts/01-node1-5gcore-netplan.sh) | Static IP setup for the 5G Core VM (netplan) |
| [`scripts/02-node2-ran-netplan.sh`](./scripts/02-node2-ran-netplan.sh) | Static IP setup for the UE/gNB VM (netplan) |
| [`scripts/03-mongodb-install.sh`](./scripts/03-mongodb-install.sh) | Installing MongoDB 4.4, used by Open5GS |
| [`scripts/04-open5gs-core-config.md`](./scripts/04-open5gs-core-config.md) | Open5GS AMF/UPF configuration, UE registration via WebUI |
| [`scripts/05-ueransim-gnb-config.yaml`](./scripts/05-ueransim-gnb-config.yaml) | UERANSIM gNB - AMF connection settings |
| [`slides/`](./slides) | Original study/practice slides (screenshots for details not captured in text) |

## Not Yet Included

- **SDN backhaul (ONOS + Mininet diamond topology) setup scripts**: the VM5 portion of the paper (ONOS controller + 4-switch backhaul) hasn't been organized into code yet. If you have the ONOS app activation / Mininet topology definition scripts, add them here.
- **VM3 (L3 router + network emulator) configuration**: routing/emulation settings linking the UE/gNB segment and the Core segment. See `01-icoin-converged-transport-core-testbed/code/` for a similar App1-r1-App2 structure to build on.
