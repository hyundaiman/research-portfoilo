#!/bin/bash
# Node#1 (5G Core VM) static IP configuration
# This IP (192.168.19.11) is from the learning/practice stage.
# In the actual paper architecture, use the IP from vm-ip-config.md
# (e.g. VM4: 10.57.0.10) instead.

sudo mkdir -p /etc/netplan
cat <<'YAML' | sudo tee /etc/netplan/01-hostonly.yaml >/dev/null
network:
  version: 2
  renderer: NetworkManager
  ethernets:
    enp0s8:
      addresses: [192.168.19.11/24]
      dhcp4: false
      dhcp6: false
      nameservers:
        addresses: [1.1.1.1,8.8.8.8]
YAML
sudo netplan apply
ip -br addr show enp0s8
