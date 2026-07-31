# Background Research: Emu5GNet

> **Not part of the 4 papers or the TNT follow-on research.** This is exploratory background reading on an existing open-source 5G/SDN network emulation framework, done while researching related work — not code from the author's own testbed.

## What is Emu5GNet?

A Docker-based emulation framework combining a full 5G architecture (5G RAN, Core, SDN switches/controller), edge computing infrastructure, and mobility simulation (SUMO) in one environment. Used here to compare WiFi vs. 5G NR performance for vehicle nodes connecting to the nearest edge server (17 access points, 3 edge data centers, 30 vehicle nodes).

Observed results: 5G showed stable, low latency (good for real-time services) while WiFi showed occasional latency spikes from congestion/interference; WiFi showed higher raw throughput in some tests.

## Files

- [`emu5gnet-overview.pptx`](./emu5gnet-overview.pptx) — what Emu5GNet is, Docker basics, WiFi vs. 5G comparison setup and results
- [`topology-code-analysis.pptx`](./topology-code-analysis.pptx) — a read-through of Emu5GNet's own topology-construction code (Mininet-WiFi based: APs, datacenters, vehicle/AP creation, SDN controller registration, REST API control interface, SUMO/TraCI integration for vehicle mobility)
