# motorESP Reverse Tunnel Relay

Bridges public HTTP traffic to an ESP8266 that sits behind CGNAT. The ESP
initiates an outbound TCP connection to this VM; browsers hit the VM's public
HTTP port and the relay pipes the bytes through the ESP's persistent socket.

```
Browser ──► :18000 (public HTTP) ──► relay ──► :19000 (ESP tunnel) ◄── ESP dials OUT
```

## Why a relay at all (not plain socat)

The ESP serves exactly ONE request at a time over its single tunnel stream.
`socat` can only pair sockets 1:1; this relay does HTTP request/response
framing so multiple concurrent browsers queue FIFO onto the one ESP socket
and responses are routed back to the right browser. If the ESP drops, queued
requests fail fast with 502; new requests 502 until the ESP reconnects.

## Quick start (local test)

```bash
node relay/tunnel_relay.js                    # tunnel:19000, http:18000
node relay/test/fake_esp.js                   # pretend-ESP → connects to :19000
curl -i http://localhost:18000/status          # → 200 from fake ESP
curl -i http://localhost:18000/                # fake ESP killed → 502
```

Env overrides: `TUNNEL_PORT` (19000) · `HTTP_PORT` (18000) · `IDLE_MS` (90000).

**Reserved IoT port range (relay VM):** HTTP 18000-18099, ESP tunnels 19000-19099.
Current: motorESP HTTP=18000, motorESP tunnel=19000. Future IoT devices take the
next free port in each band. Keep both bands on the same VM so one iptables
rule set covers all IoT traffic.

## Deploy on the VM (systemd)

```bash
sudo mkdir -p /opt/tunnel-relay
sudo cp relay/tunnel_relay.js /opt/tunnel-relay/
sudo cp relay/tunnel-relay.service /etc/systemd/system/
sudo systemctl daemon-reload
sudo systemctl enable --now tunnel-relay
journalctl -u tunnel-relay -f
```

Firewall (on the VM **and** any cloud security group). This VM uses
`iptables` + `netfilter-persistent` (no ufw). Its INPUT chain ends with a
catch-all `REJECT icmp-host-prohibited`, so ACCEPT rules for both relay
ports are REQUIRED or the ESP's SYN is rejected (`No route to host`):

```bash
sudo iptables -I INPUT 1 -p tcp --dport 18000:18099 -j ACCEPT   # IoT HTTP relays
sudo iptables -I INPUT 1 -p tcp --dport 19000:19099 -j ACCEPT   # IoT ESP tunnels
sudo netfilter-persistent save                           # persist across reboots
```

NOTE: cloud security-list ingress rules alone are NOT enough — the edge
instance/NAT that owns the public IP must also forward TCP 18000-18099 and
19000-19099 to this VM's private IP (10.0.0.63:18000-18099 / 10.0.0.63:19000-19099),
and the VM's own iptables must ACCEPT them. Verify:
`curl http://<PUBLIC_IP>:18000/status` should return the ESP's JSON with
`"tunnel":"connected"`.

## Firmware side

In `config.h` on the ESP set:

```c
#define TUNNEL_HOST "68.233.98.190"   // this VM's public IP (numeric only)
#define TUNNEL_PORT 19000             // within reserved 19000–19099 band
```

Empty `TUNNEL_HOST` = tunnel disabled (LAN-only). The ESP reconnects with
3s→30s backoff, TCP keepalive (30s/10s/3) keeps the CGNAT mapping alive, and
`/status` exposes `"tunnel":"connected|connecting|wait_wifi|disabled"`.

## Behavior notes

- Only ONE ESP tunnel socket is used at a time; a new ESP connection
  replaces the old one.
- Max 8 concurrent browsers (503 beyond), 90s browser idle timeout,
  8 MB request buffer cap.
- Requests are forwarded only when complete (head + Content-Length body);
  responses are matched by queue order, supporting Content-Length, chunked,
  and bodyless (204/304/HEAD) framing.
- Unsolicited ESP bytes (none expected — ESP sends nothing without a
  request) are discarded and logged.