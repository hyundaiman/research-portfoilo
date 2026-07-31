#!/bin/bash
# Node#2 (5G RAN VM: UERANSIM UE/gNB) static IP configuration
# This IP (192.168.19.12) is from the learning/practice stage.
# In the actual paper architecture, use the IP from vm-ip-config.md
# (e.g. VM1/VM2: 10.56.0.x) instead.

sudo mkdir -p /etc/netplan
cat <<'YAML' | sudo tee /etc/netplan/01-hostonly.yaml >/dev/null
network:
  version: 2
  renderer: NetworkManager
  ethernets:
    enp0s8:
      addresses: [192.168.19.12/24]
      dhcp4: false
      dhcp6: false
      nameservers:
        addresses: [1.1.1.1,8.8.8.8]
YAML
sudo netplan apply
ip -br addr show enp0s8
