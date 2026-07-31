# Extended Scenario Network Configuration

**Topology**: `UERANSIM → TNT1 → Mininet(ONOS) → TNT2 → Open5GS`

Unlike the basic scenario (UERANSIM–TNT–Open5GS, no SDN), this configuration splits TNT into two (TNT1/TNT2) with a Mininet/ONOS-based transport network (TN) in between, so each segment's eBPF filter can separately handle uplink/downlink traffic.

`/etc/netplan/00-installer-config.yaml` for each VM:

## UERANSIM VM
```yaml
network:
  version: 2
  renderer: networkd
  ethernets:
    enp0s3:
      dhcp4: true
    enp0s9:
      addresses: [10.52.0.10/24]
      routes:
        - to: 10.53.0.0/24
          via: 10.52.0.20
        - to: 10.54.0.0/24
          via: 10.52.0.20
        - to: 10.55.0.0/24
          via: 10.52.0.20
```
Apply: `sudo netplan apply`

## TNT1 VM
```yaml
network:
  version: 2
  renderer: networkd
  ethernets:
    enp0s3:
      dhcp4: true
    enp0s8:
      addresses: [10.52.0.20/24]
      routes:
        - to: 10.51.0.0/24
          via: 10.52.0.10
    enp0s9:
      addresses: [10.53.0.10/24]
      routes:
        - to: 10.54.0.0/24
          via: 10.53.0.20
        - to: 10.55.0.0/24
          via: 10.53.0.20
```
Apply: `sudo netplan apply && echo "net.ipv4.ip_forward=1" | sudo tee -a /etc/sysctl.conf && sudo sysctl -p`

## Mininet (TN) VM
```yaml
network:
  version: 2
  renderer: networkd
  ethernets:
    enp0s3:
      dhcp4: true
    enp0s8:
      addresses: [10.53.0.20/24]
      routes:
        - to: 10.52.0.0/24
          via: 10.53.0.10
        - to: 10.51.0.0/24
          via: 10.53.0.10
    enp0s9:
      addresses: [10.54.0.10/24]
      routes:
        - to: 10.55.0.0/24
          via: 10.54.0.20
```
Apply: `sudo netplan apply && echo "net.ipv4.ip_forward=1" | sudo tee -a /etc/sysctl.conf && sudo sysctl -p`

## TNT2 VM
```yaml
network:
  version: 2
  renderer: networkd
  ethernets:
    enp0s3:
      dhcp4: true
    enp0s8:
      addresses: [10.54.0.20/24]
      routes:
        - to: 10.53.0.0/24
          via: 10.54.0.10
        - to: 10.52.0.0/24
          via: 10.54.0.10
        - to: 10.51.0.0/24
          via: 10.54.0.10
    enp0s9:
      addresses: [10.55.0.10/24]
```
Apply: `sudo netplan apply && echo "net.ipv4.ip_forward=1" | sudo tee -a /etc/sysctl.conf && sudo sysctl -p`

## Open5GS VM
```yaml
network:
  version: 2
  renderer: networkd
  ethernets:
    enp0s3:
      dhcp4: true
    enp0s8:
      addresses: [10.55.0.20/24]
      routes:
        - to: 10.54.0.0/24
          via: 10.55.0.10
        - to: 10.53.0.0/24
          via: 10.55.0.10
        - to: 10.52.0.0/24
          via: 10.55.0.10
```
Apply and set up NAT:
```bash
sudo netplan apply
sudo iptables -t nat -A POSTROUTING -s 10.45.0.0/16 -o enp0s3 -j MASQUERADE
sudo netfilter-persistent save
```

## eBPF TC Filter (same for TNT1 / TNT2)
```bash
mkdir ~/eBPF && sudo apt install -y clang llvm libbpf-dev iproute2 linux-tools-$(uname -r)
cd ~/eBPF && sudo bpftool btf dump file /sys/kernel/btf/vmlinux format c > vmlinux.h
cd ~/eBPF && clang -O2 -target bpf -c upf_proxy.c -o upf_proxy.o

sudo tc qdisc del dev enp0s8 clsact 2>/dev/null && sudo tc qdisc add dev enp0s8 clsact
sudo tc filter add dev enp0s8 ingress bpf da obj upf_proxy.o sec tc
sudo tc qdisc del dev enp0s9 clsact 2>/dev/null && sudo tc qdisc add dev enp0s9 clsact
sudo tc filter add dev enp0s9 ingress bpf da obj upf_proxy.o sec tc

# Confirm the filter was applied
sudo tc filter show dev enp0s8 ingress && sudo tc filter show dev enp0s9 ingress
```

## Verification
```bash
# (1) Generate traffic from UERANSIM
ping -I uesimtun0 8.8.8.8

# (2) Confirm packet passage on Mininet
sudo tcpdump -ni enp0s8 udp port 2152 -v

# (3) Check QFI in TNT1 / TNT2 trace_pipe logs
sudo cat /sys/kernel/debug/tracing/trace_pipe
```
