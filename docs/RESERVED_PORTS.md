# Reserved IoT Ports — Relay VM

This document reserves TCP port bands on the reverse-tunnel relay VM (public IP `68.233.98.190`, private IP `10.0.0.63`) so any current or future IoT device can be added without port collisions. Any project folder, deploy script, or chat process can reference this file.

## Reserved bands (Option A)

| Band | Ports | Purpose | Current use |
|------|-------|---------|-------------|
| IoT HTTP relays | `18000`–`18099` | Public-facing HTTP that browsers hit; relay bridges to the ESP tunnel | motorESP HTTP = `18000` |
| IoT ESP tunnels | `19000`–`19099` | Outbound raw-TCP tunnel the ESP dials into (ESP → relay); must be publicly reachable | motorESP tunnel = `19000` |

## Assignment rule

When adding a new IoT device to this relay VM, take the **next free port in each band**:
- HTTP: `18001`, `18082`, … up to `18099`
- Tunnel: `19001`, `19002`, … up to `19099`

Keep both bands on the same VM so one `iptables` rule set covers all IoT traffic.

## Firewall (VM iptables + netfilter-persistent)

The VM's INPUT chain ends with a catch-all `REJECT icmp-host-prohibited`, so explicit ACCEPT rules for both bands are required:

```bash
sudo iptables -I INPUT 1 -p tcp --dport 18000:18099 -j ACCEPT   # IoT HTTP relays
sudo iptables -I INPUT 1 -p tcp --dport 19000:19099 -j ACCEPT   # IoT ESP tunnels
sudo netfilter-persistent save                                  # persist across reboots
```

Cloud security-group ingress rules alone are **not enough**. The edge instance/NAT that owns the public IP must also forward TCP `18000`–`18099` and `19000`–`19099` to the VM's private IP `10.0.0.63`, and the VM's own iptables must ACCEPT them.

Verify: `curl http://<PUBLIC_IP>:18000/status` should return the ESP's JSON with `"tunnel":"connected"`.

## Firmware side (motorESP)

In `config.h` on the ESP:

```c
#define TUNNEL_HOST "68.233.98.190"   // VM public IP (numeric only)
#define TUNNEL_PORT 19000             // within reserved 19000–19099 band
```

Empty `TUNNEL_HOST` = tunnel disabled (LAN-only).

**Important:** The VM relay process (`relay/tunnel_relay.js`) must be started with `TUNNEL_PORT=19000 HTTP_PORT=18000` (env overrides) to match. Both sides must agree.

## Related files

- `relay/README.md` — VM-side relay deploy + systemd unit
- `tunnel_client.h` — ESP-side tunnel client (`TunnelWebServer`)
- `config.h` — `TUNNEL_HOST`/`TUNNEL_PORT` defines
- `AGENTS.md` — network reverse-tunnel section (cross-references this doc)