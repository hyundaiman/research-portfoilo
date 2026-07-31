# Open5GS Core Configuration (Node#1 / VM4)

## Firewall & IP Forwarding
To connect the UPF to the WAN (internet), enable IP forwarding and add a NAT rule to iptables.
If the firewall shows as "inactive", that's expected (not a misconfiguration).

## AMF / UPF Core Address Configuration
```bash
sudo nano /etc/open5gs/upf.yaml
sudo nano /etc/open5gs/amf.yaml
```
- Set the UPF and AMF addresses to the Core VM's IP (e.g. 192.168.19.11 in the practice stage; use the actual VM4 IP in deployment)
- After changes, restart the services:
```bash
sudo systemctl restart open5gs-upfd
sudo systemctl restart open5gs-amfd
```
- AMF (N2, NGAP/SCTP) and UPF (N3, GTP) run on the same IP but don't conflict, since they use different ports/protocols.

## Registering a UE (Subscriber) via WebUI
1. Install Node.js, then install the Open5GS WebUI
2. Open `http://localhost:9999` in a browser
3. Log in: `admin` / `1423`
4. Add a subscriber — IMSI: `999700000000001` (leave other fields at default)
