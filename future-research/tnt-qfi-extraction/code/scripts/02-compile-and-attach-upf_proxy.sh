#!/bin/bash
# Compile the eBPF source and attach it as a TC filter on an interface.
# The source is included at ../src/gtpu_pass.c (referred to as upf_proxy.c
# in the original slides/scripts) — copy it into ~/eBPF before running this,
# or adjust the filename below to match.
#
# Choosing the interface:
# - Interface for TNT to process uplink (UE -> internet) traffic -> the one connected to UERANSIM
# - Interface for TNT to process downlink (internet -> UE) traffic -> the one connected to Open5GS
# - Can be applied to multiple interfaces (e.g. the basic scenario applies it to both)

IFACE=enp0s8   # replace with the actual interface name for your environment

cd ~/eBPF
clang -O2 -target bpf -c upf_proxy.c -o upf_proxy.o

sudo tc qdisc del dev "$IFACE" clsact 2>/dev/null
sudo tc qdisc add dev "$IFACE" clsact
sudo tc filter add dev "$IFACE" ingress bpf da obj upf_proxy.o sec tc

# Confirm the filter was applied
sudo tc filter show dev "$IFACE" ingress

# Watch live traffic logs (TEID/QFI etc. from GTP-U packets)
sudo cat /sys/kernel/debug/tracing/trace_pipe
