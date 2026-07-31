#!/bin/bash
# Install the eBPF toolchain on the TNT VM (Ubuntu 22.04)
# Preparation steps for compiling upf_proxy.c and applying it to network interfaces

# 1) Enable IP forwarding
echo "net.ipv4.ip_forward=1" | sudo tee -a /etc/sysctl.conf
sudo sysctl -p

# 2) Create working directory and install required libraries
mkdir -p ~/eBPF
sudo apt update
sudo apt install -y clang llvm libbpf-dev iproute2 \
  linux-tools-$(uname -r) linux-cloud-tools-$(uname -r)

# 3) Verify installation
which bpftool

# 4) Extract kernel BTF info into a header file (included by upf_proxy.c)
cd ~/eBPF
sudo bpftool btf dump file /sys/kernel/btf/vmlinux format c > vmlinux.h
ls -lh vmlinux.h
