# 🌐 Network Protocols Across OSI Layers — Complete Interview Guide

> Every important protocol: **What** it is, **Why** it exists, **How** it works — organized by OSI layer.

---

## 📌 Table of Contents

- [OSI Model Overview](#osi-model-overview)
- [Layer 1 — Physical](#layer-1--physical)
- [Layer 2 — Data Link](#layer-2--data-link)
  - [Ethernet (IEEE 802.3)](#ethernet-ieee-8023)
  - [ARP (Address Resolution Protocol)](#arp-address-resolution-protocol)
  - [STP (Spanning Tree Protocol)](#stp-spanning-tree-protocol)
  - [Wi-Fi (IEEE 802.11)](#wi-fi-ieee-80211)
- [Layer 3 — Network](#layer-3--network)
  - [IP (IPv4 & IPv6)](#ip-ipv4--ipv6)
  - [ICMP](#icmp)
  - [OSPF](#ospf)
  - [BGP](#bgp)
  - [NAT](#nat)
- [Layer 4 — Transport](#layer-4--transport)
  - [TCP](#tcp-transmission-control-protocol)
  - [UDP](#udp-user-datagram-protocol)
  - [TCP vs UDP](#tcp-vs-udp)
- [Layer 5 — Session](#layer-5--session)
  - [TLS/SSL (Session aspect)](#tlsssl)
  - [NetBIOS / RPC](#netbios--rpc)
- [Layer 6 — Presentation](#layer-6--presentation)
  - [TLS/SSL (Encryption aspect)](#tlsssl-encryption)
  - [MIME](#mime)
  - [Serialization Formats](#serialization-formats)
- [Layer 7 — Application](#layer-7--application)
  - [HTTP / HTTPS](#http--https)
  - [DNS](#dns)
  - [DHCP](#dhcp)
  - [FTP / SFTP](#ftp--sftp)
  - [SMTP / IMAP / POP3](#smtp--imap--pop3)
  - [SSH](#ssh)
  - [WebSocket](#websocket)
  - [gRPC](#grpc)
  - [QUIC](#quic)
- [Protocol Selection Guide](#protocol-selection-guide)
- [Key Interview Questions](#key-interview-questions)
- [Master Cheat Sheet](#master-cheat-sheet)

---

## OSI Model Overview

```
┌─────────────────────────────────────────────────────────────────────┐
│                         OSI MODEL                                   │
├────────┬──────────────┬──────────────────────────────────────────── ┤
│ Layer  │     Name     │  Key Protocols / Standards                  │
├────────┼──────────────┼─────────────────────────────────────────────┤
│   7    │ Application  │ HTTP, HTTPS, DNS, DHCP, FTP, SMTP, SSH,     │
│        │              │ WebSocket, gRPC, QUIC, IMAP, POP3, Telnet   │
├────────┼──────────────┼─────────────────────────────────────────────┤
│   6    │ Presentation │ TLS/SSL (encryption), MIME, JSON, XML,      │
│        │              │ ASCII, Unicode, JPEG, MP4, gzip             │
├────────┼──────────────┼─────────────────────────────────────────────┤
│   5    │   Session    │ TLS/SSL (handshake), NetBIOS, RPC,          │
│        │              │ PPTP, L2TP, SQL sessions                    │
├────────┼──────────────┼─────────────────────────────────────────────┤
│   4    │  Transport   │ TCP, UDP, SCTP, DCCP                        │
├────────┼──────────────┼─────────────────────────────────────────────┤
│   3    │   Network    │ IP (v4/v6), ICMP, OSPF, BGP, RIP, NAT,     │
│        │              │ IPSec, IGMP                                 │
├────────┼──────────────┼─────────────────────────────────────────────┤
│   2    │  Data Link   │ Ethernet, Wi-Fi (802.11), ARP, MAC,        │
│        │              │ STP, PPP, VLAN (802.1Q)                    │
├────────┼──────────────┼─────────────────────────────────────────────┤
│   1    │   Physical   │ Ethernet cables, Fiber, Wi-Fi signals,      │
│        │              │ USB, Bluetooth physical, NFC physical       │
└────────┴──────────────┴─────────────────────────────────────────────┘
```

### Data at Each Layer

```
Application   →  Data / Message
Presentation  →  Encoded / Encrypted Data
Session       →  Managed Data
Transport     →  Segment (TCP) / Datagram (UDP)
Network       →  Packet
Data Link     →  Frame
Physical      →  Bits / Signals
```

### Mnemonic to Remember OSI Layers

```
Top → Bottom:  "All People Seem To Need Data Processing"
Bottom → Top:  "Please Do Not Throw Sausage Pizza Away"

7=Application, 6=Presentation, 5=Session, 4=Transport,
3=Network, 2=Data Link, 1=Physical
```

---

## Layer 1 — Physical

**What:** Deals with the actual **physical transmission** of raw bits over a medium (cable, fiber, radio).

**Why:** Something must define how 0s and 1s become electrical signals, light pulses, or radio waves.

**How:** Encodes bits as:
- **Electrical signals** (Ethernet copper cables)
- **Light pulses** (Fiber optic)
- **Radio waves** (Wi-Fi, Bluetooth)

**Key Standards:**

| Standard | Medium | Speed |
|---|---|---|
| Cat5e / Cat6 cable | Copper | 1 Gbps / 10 Gbps |
| Fiber Optic (SMF/MMF) | Light | 10–400 Gbps |
| IEEE 802.11 (Wi-Fi) | Radio | up to 9.6 Gbps (Wi-Fi 6) |
| USB | Copper | up to 40 Gbps (USB4) |
| Bluetooth | Radio | up to 2 Mbps |

> **Interview Note:** Layer 1 has no addressing or error correction — that's Layer 2's job. Layer 1 is just "put the bits on the wire."

---

## Layer 2 — Data Link

**What:** Responsible for **node-to-node** data transfer on the **same network segment**. Uses **MAC addresses**.

**Why:** Layer 1 just sends bits; Layer 2 organizes them into **frames**, adds source/destination hardware addresses, and handles error detection.

**Two Sub-layers:**
- **LLC (Logical Link Control)** — flow control, error checking
- **MAC (Media Access Control)** — hardware addressing, media access

---

### Ethernet (IEEE 802.3)

**What:** The dominant wired LAN technology. Defines how data is framed and transmitted over copper/fiber cables.

**Why:** Replaced Token Ring and other LAN technologies due to simplicity, speed, and cost.

**How — Ethernet Frame Structure:**

```
┌──────────┬────────┬────────┬──────┬──────────────┬─────┐
│Preamble  │  Dest  │  Src   │ Type │   Payload    │ FCS │
│ 8 bytes  │MAC 6B  │MAC 6B  │ 2B   │ 46–1500 bytes│ 4B  │
└──────────┴────────┴────────┴──────┴──────────────┴─────┘

Preamble: Synchronization bits (10101010...)
Dest MAC: Who is this frame for?
Src MAC:  Who sent it?
Type:     0x0800=IPv4, 0x0806=ARP, 0x86DD=IPv6
Payload:  The actual data (IP packet lives here)
FCS:      CRC-32 error detection
```

**Maximum Transmission Unit (MTU):** 1500 bytes (standard Ethernet payload)

---

### ARP (Address Resolution Protocol)

**What:** Maps an **IP address** (Layer 3) to a **MAC address** (Layer 2) on a local network.

**Why:** Devices know each other's IPs (logical addresses) but switches/NICs work with MAC addresses (physical addresses). ARP bridges this gap.

**How:**

```
Scenario: Device A (192.168.1.1) wants to send to Device B (192.168.1.2)

Step 1: A broadcasts ARP Request to ALL devices
        "Who has 192.168.1.2? Tell 192.168.1.1"
        Dest MAC: FF:FF:FF:FF:FF:FF (broadcast)

Step 2: B responds with ARP Reply (unicast)
        "192.168.1.2 is at AA:BB:CC:DD:EE:FF"
        
Step 3: A caches this in its ARP Table
        A can now send frames directly to B's MAC

ARP Table (arp -a):
192.168.1.2  →  AA:BB:CC:DD:EE:FF  (dynamic, expires)
192.168.1.1  →  11:22:33:44:55:66  (local)
```

**ARP Spoofing / Poisoning:**
> Attacker sends fake ARP replies to associate their MAC with a legitimate IP → man-in-the-middle attack. Mitigation: Dynamic ARP Inspection (DAI) on switches.

**Gratuitous ARP:** A device announces its own IP↔MAC mapping without being asked (used after boot or IP change).

---

### STP (Spanning Tree Protocol)

**What:** Prevents **Layer 2 loops** in networks with redundant switches.

**Why:** If you have multiple paths between switches, Ethernet frames can loop forever (broadcast storms) since there's no TTL at Layer 2.

**How:**
```
1. Elect a Root Bridge (lowest Bridge ID = priority + MAC)
2. Every non-root switch finds its Root Port (shortest path to root)
3. On each segment, elect a Designated Port
4. All other ports = Blocked (won't forward frames)
5. Result: A loop-free spanning tree topology

Port States: Blocking → Listening → Learning → Forwarding → Disabled
```

**RSTP (Rapid STP):** Faster convergence (seconds vs 30-50s for STP). Modern standard.

---

### Wi-Fi (IEEE 802.11)

**What:** Wireless LAN standard. Multiple variants: 802.11a/b/g/n/ac/ax (Wi-Fi 6).

**Why:** Provides mobility and eliminates physical cable requirements.

**How:** Uses CSMA/CA (Collision Avoidance) instead of Ethernet's CSMA/CD (Collision Detection):
```
Wired Ethernet: CSMA/CD  → detect collision AFTER it happens, retransmit
Wi-Fi: CSMA/CA           → avoid collision BEFORE it happens (random backoff, ACKs)
```

Wi-Fi Generations:
| Standard | Name | Max Speed | Frequency |
|---|---|---|---|
| 802.11b | Wi-Fi 1 | 11 Mbps | 2.4 GHz |
| 802.11g | Wi-Fi 3 | 54 Mbps | 2.4 GHz |
| 802.11n | Wi-Fi 4 | 600 Mbps | 2.4/5 GHz |
| 802.11ac | Wi-Fi 5 | 3.5 Gbps | 5 GHz |
| 802.11ax | Wi-Fi 6 | 9.6 Gbps | 2.4/5/6 GHz |

---

## Layer 3 — Network

**What:** Handles **logical addressing** and **routing** of packets across multiple networks (inter-network communication).

**Why:** Layer 2 only works within one network segment. Layer 3 allows packets to travel across the entire internet.

---

### IP (IPv4 & IPv6)

**What:** The Internet Protocol. Provides logical addressing and routing. The backbone of the internet.

**Why:** Every device needs a unique logical address to communicate globally.

**IPv4 Header (20 bytes minimum):**

```
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|Version|  IHL  |    DSCP   |ECN|         Total Length          |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|         Identification        |Flags|      Fragment Offset    |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|  Time to Live |    Protocol   |         Header Checksum       |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                       Source Address                          |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                    Destination Address                        |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
```

Key fields:
- **TTL (Time to Live):** Decremented at each router hop. Packet dropped at 0. Prevents infinite loops.
- **Protocol:** 6=TCP, 17=UDP, 1=ICMP
- **Flags:** DF (Don't Fragment), MF (More Fragments)
- **Fragment Offset:** For reassembling fragmented packets

**IPv4 vs IPv6:**

| Feature | IPv4 | IPv6 |
|---|---|---|
| Address size | 32-bit (4 bytes) | 128-bit (16 bytes) |
| Address count | ~4.3 billion | 340 undecillion |
| Notation | 192.168.1.1 | 2001:0db8::1 |
| Header size | 20–60 bytes | Fixed 40 bytes |
| Checksum | Yes (header) | No (removed for speed) |
| NAT required | Yes (address exhaustion) | No |
| Fragmentation | Routers & hosts | Hosts only |
| ARP | Yes | Replaced by NDP (Neighbor Discovery) |
| Broadcast | Yes | No (uses multicast/anycast) |
| IPSec | Optional | Built-in |
| Auto-config | DHCP | SLAAC (Stateless Address Autoconfiguration) |

**IP Address Classes (IPv4):**
```
Class A: 1.0.0.0   – 126.0.0.0    /8   (large orgs, 16M hosts)
Class B: 128.0.0.0 – 191.255.0.0  /16  (medium orgs, 65K hosts)
Class C: 192.0.0.0 – 223.255.255.0 /24 (small orgs, 254 hosts)
Class D: 224.0.0.0 – 239.x.x.x        (Multicast)
Class E: 240.0.0.0 – 255.x.x.x        (Reserved/Experimental)

Private Ranges:
10.0.0.0/8, 172.16.0.0/12, 192.168.0.0/16
```

---

### ICMP

**What:** Internet Control Message Protocol. Used for **error reporting** and **diagnostics** at the network layer.

**Why:** IP itself has no error reporting mechanism. If a packet can't be delivered, ICMP tells the sender why.

**How — Common ICMP Message Types:**

| Type | Code | Meaning |
|---|---|---|
| 0 | 0 | Echo Reply (ping response) |
| 3 | 0-15 | Destination Unreachable |
| 3 | 3 | Port Unreachable |
| 4 | 0 | Source Quench (slow down) |
| 5 | 0 | Redirect |
| 8 | 0 | Echo Request (ping) |
| 11 | 0 | Time Exceeded (TTL expired → used by traceroute) |

**Ping:**
```
ping google.com
→ Sends ICMP Echo Request (Type 8)
← Receives ICMP Echo Reply (Type 0)
Reports: round-trip time, packet loss
```

**Traceroute:**
```
Sends packets with TTL=1, 2, 3... increasing
Each router that drops the packet (TTL=0) sends back ICMP "Time Exceeded"
By collecting responses, we map the path to the destination
```

> **Interview Note:** ICMP is connectionless and has no ports. ICMP packets can be blocked by firewalls, which is why ping sometimes fails even when a service is running.

---

### OSPF (Open Shortest Path First)

**What:** A **link-state** Interior Gateway Protocol (IGP) used within an **Autonomous System (AS)** to find the best path.

**Why:** Routers need to dynamically discover and share routes. OSPF allows large networks to automatically route packets optimally.

**How:**
```
1. OSPF routers form adjacencies (neighbors) using Hello packets
2. Each router builds a Link State Database (LSDB) of the entire network
3. Dijkstra's algorithm runs to compute shortest path tree
4. Best routes installed in routing table

OSPF Packet Types:
Hello       → Discover/maintain neighbors
DBD         → Database Description (summary of LSDB)
LSR         → Link State Request
LSU         → Link State Update (actual topology data)
LSAck       → Acknowledgment
```

**Key Concepts:**
- **Area 0 (Backbone Area):** All OSPF areas must connect to area 0
- **DR/BDR:** Designated Router / Backup DR elected on broadcast networks to reduce LSA flooding
- **Cost:** Metric = 100 Mbps / interface bandwidth (lower = better)

---

### BGP (Border Gateway Protocol)

**What:** The **routing protocol of the internet**. An Exterior Gateway Protocol (EGP) that routes between Autonomous Systems (ASes).

**Why:** ISPs, cloud providers, and large organizations each manage their own AS. BGP determines how traffic flows between them.

**How:**
```
BGP Peers establish TCP connection (port 179)
Exchange full routing tables initially
Then send incremental updates

BGP uses Path Vector routing:
- Prefers routes based on AS_PATH (shorter = better)
- Policy-based routing: can prefer a longer path for business reasons

BGP Message Types:
OPEN        → Establish session, exchange capabilities
UPDATE      → Advertise/withdraw routes
NOTIFICATION → Error and session close
KEEPALIVE   → Maintain session (every 60s)
```

**iBGP vs eBGP:**
```
iBGP: BGP between routers in the SAME autonomous system
eBGP: BGP between routers in DIFFERENT autonomous systems
```

> **Interview Note:** BGP is the most critical protocol on the internet. A misconfigured BGP advertisement can cause massive internet outages (BGP hijacking). Facebook's 2021 outage was caused by a BGP route withdrawal.

---

### NAT (Network Address Translation)

**What:** Translates **private IP addresses** to a **public IP address** (and back) at a router/gateway.

**Why:** IPv4 address exhaustion. Allows many devices with private IPs to share one public IP.

**How — PAT (Port Address Translation / NAT Overload):**
```
Internal devices:
  192.168.1.10:1234  →  203.0.113.5:40001  ← NAT table entry
  192.168.1.11:5678  →  203.0.113.5:40002
  192.168.1.12:9012  →  203.0.113.5:40003

All appear as 203.0.113.5 to the outside world.
Return traffic: Router checks port → translates back.
```

**Types of NAT:**
| Type | Description |
|---|---|
| Static NAT | 1 private IP ↔ 1 public IP (permanent mapping) |
| Dynamic NAT | Pool of public IPs, assigned dynamically |
| PAT/NAT Overload | Many private IPs → 1 public IP (uses ports to differentiate) |

---

## Layer 4 — Transport

**What:** Provides **end-to-end communication** between processes on different hosts. Adds **ports** (identifies which application gets the data).

**Why:** Multiple applications on a host need to communicate simultaneously. Transport layer multiplexes and demultiplexes data to correct processes.

---

### TCP (Transmission Control Protocol)

**What:** **Reliable**, **ordered**, **connection-oriented** transport protocol.

**Why:** Many applications need guaranteed delivery (web pages, files, emails). TCP ensures every byte arrives, in order, exactly once.

**TCP Header (20 bytes minimum):**
```
Source Port (16)    | Destination Port (16)
Sequence Number (32)
Acknowledgment Number (32)
Offset|Reserved|Flags| Window Size (16)
Checksum (16)       | Urgent Pointer (16)
Options (variable)
```

**Key Flags:**
| Flag | Meaning |
|---|---|
| SYN | Synchronize (start connection) |
| ACK | Acknowledgment |
| FIN | Finish (close connection) |
| RST | Reset (force close) |
| PSH | Push data immediately |
| URG | Urgent data |

**Three-Way Handshake (Connection Setup):**
```
Client ──── SYN (seq=100) ──────────────► Server   "I want to connect"
Client ◄─── SYN-ACK (seq=200, ack=101) ── Server   "OK, and I want to connect"
Client ──── ACK (ack=201) ──────────────► Server   "Acknowledged"
            [Connection Established]
```

**Four-Way Handshake (Connection Teardown):**
```
Client ──── FIN ──► Server   "I'm done sending"
Client ◄─── ACK ─── Server   "Got it"
Client ◄─── FIN ─── Server   "I'm done too"
Client ──── ACK ──► Server   "Got it"
            [Connection Closed]
            (Client waits in TIME_WAIT state for 2*MSL)
```

**TCP Flow Control:** Sliding window — receiver advertises how much buffer space it has.
```
Sender can send up to Window Size bytes without waiting for ACK
If receiver's buffer fills: Window Size = 0 → sender pauses
```

**TCP Congestion Control:**
```
Slow Start:        Start with cwnd=1 MSS, double each RTT
Congestion Avoidance: After ssthresh, increase by 1 MSS/RTT (linear)
Fast Retransmit:   3 duplicate ACKs → retransmit without waiting for timeout
Fast Recovery:     After fast retransmit, halve cwnd, continue avoiding
```

**Well-Known TCP Ports:**
```
20, 21  → FTP (data, control)
22      → SSH
23      → Telnet
25      → SMTP
80      → HTTP
443     → HTTPS
3306    → MySQL
5432    → PostgreSQL
6379    → Redis
27017   → MongoDB
```

---

### UDP (User Datagram Protocol)

**What:** **Connectionless**, **unreliable**, **fast** transport protocol.

**Why:** Some applications prioritize speed over reliability (video streaming, gaming, DNS, VoIP). TCP's overhead is too costly for them.

**UDP Header (8 bytes — fixed):**
```
Source Port (16)  | Destination Port (16)
Length (16)       | Checksum (16)
Data...
```

**How:**
```
No handshake — just send datagrams
No acknowledgment — receiver doesn't confirm receipt
No ordering — packets may arrive out of order
No retransmission — lost packets are gone
No flow/congestion control

Overhead: 8 bytes vs TCP's 20+ bytes
```

**Well-Known UDP Ports:**
```
53    → DNS
67,68 → DHCP
69    → TFTP
123   → NTP
161   → SNMP
514   → Syslog
```

---

### TCP vs UDP

| Feature | TCP | UDP |
|---|---|---|
| **Connection** | Connection-oriented (3-way handshake) | Connectionless |
| **Reliability** | Guaranteed delivery | Best-effort (no guarantee) |
| **Ordering** | In-order delivery | No ordering |
| **Error Checking** | Checksum + retransmission | Checksum only |
| **Flow Control** | Yes (sliding window) | No |
| **Congestion Control** | Yes (slow start, etc.) | No |
| **Speed** | Slower (more overhead) | Faster (less overhead) |
| **Header Size** | 20–60 bytes | 8 bytes (fixed) |
| **Use Cases** | HTTP, FTP, SSH, Email | DNS, VoIP, Gaming, Streaming |
| **Multiplexing** | Yes | Yes |

**When to use UDP over TCP:**
- Low-latency is critical (gaming, VoIP — a late packet is worse than a lost one)
- Application handles reliability itself (QUIC, custom protocols)
- Broadcast/multicast needed (DNS, DHCP)
- Simple query-response (DNS — retransmit at app layer if needed)

---

## Layer 5 — Session

**What:** Manages **sessions** — establishing, maintaining, and terminating communication sessions between applications.

**Why:** Need to keep track of which data belongs to which conversation, especially with multiple simultaneous sessions.

**Key Responsibilities:**
- Session establishment, maintenance, teardown
- Authentication and authorization at session level
- Synchronization (checkpoints in long transfers)
- Dialog control (half-duplex vs full-duplex)

---

### TLS/SSL

> TLS spans Layers 5 & 6 — **session management** (L5) and **encryption** (L6).

**What:** Transport Layer Security. Provides encrypted, authenticated communication.

**TLS Handshake (TLS 1.3 — simplified):**
```
Client ──── ClientHello (TLS version, cipher suites, random) ──► Server
Client ◄─── ServerHello (chosen cipher, certificate, random) ──── Server
Client ◄─── Certificate (server's public key) ──────────────────── Server
Client ◄─── ServerHelloDone ────────────────────────────────────── Server
Client ──── (verify cert) ──────────────────────────────────────► (internal)
Client ──── ClientKeyExchange (generate shared secret) ──────────► Server
Client ──── ChangeCipherSpec + Finished ─────────────────────────► Server
Client ◄─── ChangeCipherSpec + Finished ─────────────────────────── Server
            [Encrypted Application Data Begins]
```

**TLS 1.3 improvements over 1.2:**
```
- 1-RTT handshake (vs 2-RTT in TLS 1.2)
- 0-RTT resumption (for known servers)
- Removed weak cipher suites (RC4, DES, 3DES)
- Forward secrecy mandatory (ECDHE only)
```

---

### NetBIOS / RPC

**NetBIOS:** Name service for Windows networks (resolves NetBIOS names to IPs). Legacy, mostly replaced by DNS.

**RPC (Remote Procedure Call):** Allows calling a function on a remote machine as if it were local. Foundation for many distributed systems.

---

## Layer 6 — Presentation

**What:** Handles **data translation**, **encryption**, **compression** — making sure data from the sender can be read by the receiver.

**Why:** Different systems use different formats (little-endian vs big-endian, ASCII vs Unicode, different compression algorithms).

**Key Responsibilities:**
- **Encoding/Decoding:** UTF-8, ASCII, Unicode
- **Encryption/Decryption:** TLS/SSL
- **Compression:** gzip, Brotli, zstd
- **Serialization:** JSON, XML, Protocol Buffers

---

### TLS/SSL (Encryption)

**Certificate Authorities (CAs):**
```
Server has a certificate signed by a trusted CA
Certificate contains: server's public key, domain, validity period, CA signature
Client verifies: Is CA trusted? Is domain correct? Is cert expired?

Chain of Trust:
Root CA (self-signed, in OS/browser trust store)
  └── Intermediate CA (signed by Root CA)
        └── Server Certificate (signed by Intermediate CA)
```

**Symmetric vs Asymmetric in TLS:**
```
Handshake: Asymmetric (RSA/ECDSA) — slow but enables key exchange
Data transfer: Symmetric (AES-GCM) — fast for bulk data

TLS uses asymmetric crypto just to securely exchange a symmetric key.
Then all application data is encrypted with that symmetric key.
```

---

### MIME

**What:** Multipurpose Internet Mail Extensions. Defines how to encode and label different types of content.

**Why:** Email and HTTP need to handle text, images, audio, video — MIME provides a standard for labeling content type.

```
Content-Type: text/html; charset=utf-8
Content-Type: application/json
Content-Type: image/jpeg
Content-Type: multipart/form-data; boundary=---123
Content-Encoding: gzip
```

---

### Serialization Formats

| Format | Layer 6 Role | Pros | Cons |
|---|---|---|---|
| **JSON** | Text encoding | Human-readable, universal | Verbose, no schema |
| **XML** | Text encoding | Self-describing, schemas | Very verbose |
| **Protocol Buffers** | Binary encoding | Compact, fast, typed | Not human-readable |
| **MessagePack** | Binary encoding | Compact JSON-like | Less common |
| **Avro** | Binary encoding | Schema evolution | Complex |
| **CBOR** | Binary encoding | Compact, IANA standard | Less tooling |

---

## Layer 7 — Application

**What:** The layer users and applications interact with directly. Defines the protocols for specific services.

---

### HTTP / HTTPS

**What:** HyperText Transfer Protocol. The foundation of the World Wide Web.

**Why:** Standard for transferring web content (HTML, JSON, images) between clients and servers.

**HTTP Methods:**
```
GET     → Retrieve a resource (safe, idempotent)
POST    → Create a resource / send data (not idempotent)
PUT     → Replace a resource completely (idempotent)
PATCH   → Partially update a resource
DELETE  → Remove a resource (idempotent)
HEAD    → GET without response body (metadata)
OPTIONS → List supported methods (used in CORS preflight)
CONNECT → Tunnel for proxies (used for HTTPS via proxy)
```

**HTTP Status Codes:**
```
1xx → Informational (100 Continue, 101 Switching Protocols)
2xx → Success       (200 OK, 201 Created, 204 No Content)
3xx → Redirect      (301 Moved Permanently, 302 Found, 304 Not Modified)
4xx → Client Error  (400 Bad Request, 401 Unauthorized, 403 Forbidden,
                     404 Not Found, 405 Method Not Allowed, 429 Too Many Requests)
5xx → Server Error  (500 Internal Server Error, 502 Bad Gateway,
                     503 Service Unavailable, 504 Gateway Timeout)
```

**HTTP Versions:**

| Version | Key Features |
|---|---|
| **HTTP/1.0** | New TCP connection per request |
| **HTTP/1.1** | Keep-alive (persistent), pipelining, chunked transfer |
| **HTTP/2** | Binary framing, multiplexing, header compression (HPACK), server push |
| **HTTP/3** | QUIC (UDP-based), 0-RTT, no head-of-line blocking |

**HTTP/2 Multiplexing:**
```
HTTP/1.1: One request at a time per connection (or pipeline — limited)
          GET /html ─► [wait] ◄─ response | GET /css ─► [wait] ◄─ response

HTTP/2:   Multiple streams over one connection simultaneously
          GET /html ──────────────────────────────────►
          GET /css  ──────────────────────────────────►  (same TCP connection)
          GET /js   ──────────────────────────────────►
          ◄─── responses arrive in any order, reassembled by stream ID ────
```

**HTTPS:** HTTP + TLS. TLS handshake happens before any HTTP data flows.

---

### DNS

**What:** Domain Name System. Translates human-readable domain names to IP addresses.

**Why:** Humans can't remember IP addresses. `google.com` is much easier than `142.250.195.46`.

**How — DNS Resolution Process:**
```
Browser: "What is the IP for www.example.com?"

1. Check local DNS cache  →  Found? Done.
2. Query OS/local resolver  →  Found? Done.
3. Query Recursive Resolver (ISP or 8.8.8.8)
   a. Ask Root Nameserver → "Try .com TLD servers"
   b. Ask TLD Nameserver (.com) → "Try example.com's nameservers"
   c. Ask Authoritative Nameserver → "www.example.com = 93.184.216.34"
4. Cache result (per TTL) and return to browser
```

**DNS Record Types:**

| Record | Purpose | Example |
|---|---|---|
| **A** | Domain → IPv4 | `example.com → 93.184.216.34` |
| **AAAA** | Domain → IPv6 | `example.com → 2606:2800:220:1::93` |
| **CNAME** | Alias to another domain | `www → example.com` |
| **MX** | Mail server | `10 mail.example.com` |
| **NS** | Authoritative nameserver | `ns1.example.com` |
| **TXT** | Arbitrary text (SPF, DKIM, verification) | `"v=spf1 include:..."` |
| **PTR** | Reverse DNS (IP → domain) | `34.216.184.93.in-addr.arpa → example.com` |
| **SOA** | Start of Authority (zone metadata) | Serial, refresh, retry |
| **SRV** | Service location | `_http._tcp 80 target.example.com` |
| **CAA** | Certificate authority authorization | `0 issue "letsencrypt.org"` |

**DNS uses UDP port 53** (small queries) and **TCP port 53** (large responses, zone transfers).

**DNS Security:**
- **DNSSEC:** Digitally signs DNS records to prevent tampering
- **DNS over HTTPS (DoH):** Encrypts DNS queries in HTTPS
- **DNS over TLS (DoT):** Encrypts DNS queries in TLS

---

### DHCP

**What:** Dynamic Host Configuration Protocol. Automatically assigns IP addresses and network config to devices.

**Why:** Manually configuring IP, subnet mask, gateway, and DNS for every device is impractical.

**How — DORA Process:**
```
Client ──── DISCOVER (broadcast) ──────────────────► Server
            "I need an IP address!"
            (src: 0.0.0.0, dst: 255.255.255.255)

Client ◄─── OFFER ──────────────────────────────── Server
            "Here's an offer: 192.168.1.50, valid 24h"

Client ──── REQUEST (broadcast) ───────────────────► Server
            "I accept 192.168.1.50 from THAT server"
            (broadcasts so other DHCP servers know)

Client ◄─── ACKNOWLEDGE ────────────────────────── Server
            "Confirmed! IP is yours for 24h (lease)"

DHCP Provides:
- IP Address
- Subnet Mask
- Default Gateway
- DNS Server(s)
- Lease Duration
```

**DHCP Lease Renewal:**
```
At 50% of lease: Client unicasts REQUEST to renew with same server
At 87.5% of lease: Client broadcasts REQUEST (if first server didn't respond)
At 100%: Lease expires, stop using IP, start DORA again
```

**DHCP uses UDP port 67 (server) and 68 (client).**

---

### FTP / SFTP

**What:** File Transfer Protocol. Used for transferring files between hosts.

**Why:** Needed a standard way to upload/download files before HTTP was common.

**How — FTP has TWO TCP connections:**
```
Control Connection: Port 21 — commands (USER, PASS, LIST, RETR, STOR)
Data Connection:    Port 20 (Active) or ephemeral (Passive) — actual file data

Active Mode:
Client ──── PORT command (tells server client's IP:port) ──► Server
Server ──── connects to client's data port from port 20 ──► Client

Passive Mode (PASV):
Client ──── PASV command ────────────────────────────────► Server
Client ◄─── server sends its IP:port to connect to ──────── Server
Client ──── opens data connection to server ─────────────► Server
```

> **Passive mode** is preferred because firewalls often block inbound connections to clients (Active mode requires server to initiate to client).

**FTP Security Issues:** Sends credentials in **plaintext**. Use alternatives:

| Protocol | Port | Security | Description |
|---|---|---|---|
| **FTP** | 21 | None | Plaintext, insecure |
| **FTPS** | 990 | TLS | FTP + TLS |
| **SFTP** | 22 | SSH | File transfer over SSH (different from FTPS!) |
| **SCP** | 22 | SSH | Simple copy over SSH |

---

### SMTP / IMAP / POP3

**What:** Email protocols — SMTP sends email, IMAP/POP3 receive email.

**Why:** Email needs standardized protocols for sending between servers and retrieving from mailboxes.

**How — Email Flow:**
```
Alice's Email Client (alice@gmail.com) sends email to bob@yahoo.com

1. Client → Alice's SMTP Server (gmail.com):465/587
   "Send this email for me" (AUTH + MAIL FROM + RCPT TO + DATA)

2. Gmail's SMTP → Yahoo's SMTP (MX lookup via DNS)
   Server-to-server SMTP transfer on port 25

3. Yahoo stores in Bob's mailbox

4. Bob's client → Yahoo's IMAP/POP3 Server
   "Give me my emails"
```

**SMTP Commands:**
```
EHLO domain         → Greet server, list capabilities
AUTH LOGIN/PLAIN    → Authenticate
MAIL FROM:          → Sender's address
RCPT TO:            → Recipient's address
DATA                → Start email body (end with ".")
QUIT                → End session
```

**IMAP vs POP3:**

| Feature | IMAP (Port 143/993) | POP3 (Port 110/995) |
|---|---|---|
| Sync | Syncs across all devices | Downloads and (usually) deletes from server |
| Email stored | On server | On local device |
| Multiple devices | Great (all see same) | Poor (email on one device) |
| Offline access | Limited | Yes |
| Modern use | Standard | Legacy |

**Email Security:**
- **SPF:** Which servers can send email for this domain (TXT record)
- **DKIM:** Cryptographic signature on emails
- **DMARC:** Policy — what to do if SPF/DKIM fails

---

### SSH

**What:** Secure Shell. Encrypted protocol for remote login, command execution, and tunneling.

**Why:** Replaced insecure Telnet (plaintext). Provides encrypted, authenticated remote access.

**How:**
```
1. TCP connection on port 22
2. Protocol negotiation (SSH-2.0)
3. Key Exchange (Diffie-Hellman / ECDH)
   → Both sides derive shared session key without transmitting it
4. Server Authentication: Client verifies server's host key
5. User Authentication: Password, Public Key (most common), or certificate
6. Encrypted channel established
7. Multiple channels multiplexed (interactive shell, file transfer, port forwarding)
```

**SSH Key Authentication:**
```
User generates key pair: private key (secret) + public key
User puts public key on server (~/.ssh/authorized_keys)

Login:
Server sends challenge encrypted with user's public key
Client decrypts with private key, proves identity
No password needed!
```

**SSH Features:**
```
Remote shell:           ssh user@host
File copy:              scp file.txt user@host:/path/
SFTP:                   sftp user@host
Port Forwarding (Local): ssh -L 8080:localhost:80 user@host
                         → access host's port 80 via local 8080
Port Forwarding (Remote): ssh -R 9090:localhost:3000 user@host
                          → expose local port 3000 on host's 9090
Dynamic (SOCKS proxy):  ssh -D 1080 user@host
                        → route all traffic through SSH host
```

---

### WebSocket

**What:** Full-duplex, persistent, bidirectional protocol over a single TCP connection.

**Why:** HTTP's request-response model is inadequate for real-time bidirectional apps.

**How:** Upgrades from HTTP via `101 Switching Protocols`. See the [WebSocket Interview Guide](websocket-interview-guide.md) for full details.

```
ws://  = WebSocket over TCP (port 80)
wss:// = WebSocket over TLS (port 443)

Handshake: HTTP GET + Upgrade: websocket → 101 Switching Protocols
Data: Binary frames (2-10 byte header vs HTTP's ~300 bytes)
Close: FIN frame (opcode 0x8) + close code
```

---

### gRPC

**What:** Google's open-source **Remote Procedure Call** framework. Uses **Protocol Buffers** over **HTTP/2**.

**Why:** REST/JSON has overhead (text parsing, no strict types, no streaming). gRPC provides efficient, typed, streaming RPCs ideal for microservices.

**How:**
```
1. Define service in .proto file:
   service UserService {
     rpc GetUser (UserRequest) returns (UserResponse);
     rpc ListUsers (ListRequest) returns (stream UserResponse);
   }

2. gRPC generates client & server stubs in your language
3. Client calls methods like local function calls
4. Under the hood: HTTP/2 frames carry binary Protobuf data
```

**gRPC Streaming Types:**
```
Unary:           Client sends 1 request → Server sends 1 response
Server Streaming: Client sends 1 request → Server sends stream of responses
Client Streaming: Client sends stream → Server sends 1 response
Bidirectional:   Client sends stream ↔ Server sends stream (simultaneously)
```

**gRPC vs REST:**

| Feature | REST | gRPC |
|---|---|---|
| Protocol | HTTP/1.1 or 2 | HTTP/2 (required) |
| Data Format | JSON (text) | Protocol Buffers (binary) |
| API Contract | OpenAPI/Swagger | .proto files (strict schema) |
| Code Generation | Optional | Built-in |
| Streaming | Limited (SSE, WS) | Native (4 modes) |
| Browser Support | Universal | Limited (needs grpc-web) |
| Performance | Good | Excellent |
| Human-readable | Yes | No (binary) |
| Error handling | HTTP status codes | gRPC status codes |

---

### QUIC

**What:** Quick UDP Internet Connections. A new transport protocol developed by Google, now standardized as **RFC 9000**. Foundation of **HTTP/3**.

**Why:** TCP has fundamental limitations:
- **Head-of-line blocking:** One lost packet blocks all streams
- **Slow handshake:** TCP + TLS = 2-3 RTT before data flows
- **Ossification:** Middleboxes (firewalls, NATs) can't be updated for TCP changes

**How:**
```
QUIC runs over UDP and implements:
✅ Reliable delivery (at the application level)
✅ Multiplexed streams (no head-of-line blocking between streams)
✅ 0-RTT connection establishment (for known servers)
✅ Connection migration (change IP/port without reconnecting)
✅ Built-in TLS 1.3 (can't run without encryption)

TCP + TLS 1.2:   SYN, SYN-ACK, ACK, TLS ClientHello, TLS ServerHello...
                 = 3 RTT before first byte of data

QUIC + TLS 1.3:  1 RTT for new connections
                 0 RTT for known servers (0-RTT resumption)
```

**QUIC Streams:**
```
Multiple independent streams within one QUIC connection
Packet loss on stream 1 does NOT block stream 2
vs TCP where one loss = all streams wait for retransmit
```

**HTTP/3 = HTTP/2 semantics + QUIC transport**

---

## Protocol Selection Guide

```
What are you building?

├── Web API?
│     ├── Simple CRUD, browser clients → REST (HTTP/HTTPS + JSON)
│     ├── Internal microservices       → gRPC (performance + typing)
│     └── Public GraphQL API           → GraphQL over HTTP
│
├── Real-time features?
│     ├── Server → Client only (notifications, feeds) → SSE
│     ├── Bidirectional (chat, gaming, collab)        → WebSocket
│     └── Audio/Video calls                           → WebRTC
│
├── File transfer?
│     ├── Secure, modern               → SFTP / SCP (over SSH)
│     ├── Legacy systems               → FTPS
│     └── Simple web upload            → HTTP multipart POST
│
├── Sending email?
│     ├── Submission (client → server) → SMTP port 587 (STARTTLS)
│     └── Retrieval (client → mailbox) → IMAP port 993 (TLS)
│
├── Remote server access?
│     └── SSH (always, never Telnet)
│
└── Performance-critical app?
      ├── Minimize latency             → QUIC / HTTP/3
      ├── Binary protocol              → gRPC + Protobuf
      └── UDP with custom reliability  → Custom protocol over UDP
```

---

## Key Interview Questions

### Q1: What is the difference between TCP and UDP?
> **TCP:** Reliable, ordered, connection-oriented. Uses 3-way handshake. Good for HTTP, FTP, SSH.
> **UDP:** Unreliable, connectionless, fast. Good for DNS, VoIP, gaming, streaming. Application handles any needed reliability.

### Q2: What happens when you type a URL in a browser?
```
1. DNS resolution: domain → IP (UDP/53)
2. TCP handshake (3-way) with server's IP:443
3. TLS handshake (certificates, shared key)
4. HTTP GET request sent (L7)
5. Server responds with HTML
6. Browser parses HTML, fetches more resources (CSS, JS, images)
7. Each sub-resource: may reuse TCP connection (keep-alive / HTTP/2 multiplexing)
8. Page renders
```

### Q3: What is ARP and when is it used?
> ARP resolves an IP address to a MAC address within the same local network segment. Used every time a device sends data to another IP on the same subnet. Results are cached in the ARP table. ARP spoofing is a common MITM attack vector.

### Q4: What is the difference between routing and switching?
```
Switching (L2): Uses MAC addresses. Works within a LAN. Learns which MAC is on which port.
Routing  (L3): Uses IP addresses. Works between networks. Consults routing table for next hop.
```

### Q5: How does HTTPS actually work end-to-end?
```
1. TCP connection established
2. TLS ClientHello (cipher suites, random)
3. TLS ServerHello (chosen cipher, certificate)
4. Client validates certificate (chain of trust, expiry, domain)
5. Key exchange (ECDHE) → shared session key
6. ChangeCipherSpec → all further data encrypted with AES-GCM
7. HTTP request/response flows encrypted inside TLS
```

### Q6: What is the TTL field in an IP packet and why does traceroute work?
> TTL (Time To Live) starts at some value (e.g., 64) and is decremented by each router. At 0, the router drops the packet and sends an ICMP "Time Exceeded" back to the source. Traceroute exploits this by sending packets with TTL=1, 2, 3... Each hop reveals itself via the ICMP error, mapping the entire path.

### Q7: What is BGP and why is it critical?
> BGP is the routing protocol between Autonomous Systems (ISPs, companies). It's the protocol that makes the global internet work — determining how traffic flows between organizations. A BGP misconfiguration can cause massive outages (e.g., Facebook 2021: withdrew its own BGP routes, became unreachable).

### Q8: What's the difference between IMAP and POP3?
> IMAP stores email on the server and syncs across all devices (modern standard). POP3 downloads and deletes from the server — only accessible from one device. IMAP uses port 143 (993 with TLS), POP3 uses port 110 (995 with TLS).

### Q9: Why is QUIC better than TCP for HTTP?
> QUIC runs over UDP and solves TCP's limitations: (1) No head-of-line blocking between streams, (2) 1-RTT (or 0-RTT) vs 3-RTT for TCP+TLS, (3) Connection migration (changing Wi-Fi to cellular doesn't drop the connection), (4) Built-in encryption (TLS 1.3 mandatory).

### Q10: What is the difference between SFTP and FTPS?
> FTPS = FTP over TLS (adds TLS to the traditional FTP protocol, uses port 990). SFTP = SSH File Transfer Protocol (completely different protocol that runs over SSH on port 22 — not related to FTP despite the name). SFTP is generally preferred as it only needs one port and uses SSH's security model.

---

## Master Cheat Sheet

```
OSI LAYER QUICK REFERENCE
═════════════════════════════════════════════════════════════════════
L7 APPLICATION  │ HTTP(S):80/443  DNS:53  DHCP:67  SSH:22
                │ SMTP:25/587  IMAP:143/993  POP3:110/995
                │ FTP:21  WebSocket:80/443  gRPC:HTTP2  QUIC:UDP
─────────────────┼───────────────────────────────────────────────────
L6 PRESENTATION │ TLS/SSL encryption, MIME types, gzip/Brotli
                │ JSON, XML, Protobuf, Unicode/ASCII
─────────────────┼───────────────────────────────────────────────────
L5 SESSION      │ TLS handshake, NetBIOS, RPC sessions
─────────────────┼───────────────────────────────────────────────────
L4 TRANSPORT    │ TCP: reliable, ordered, connection-oriented
                │ UDP: fast, connectionless, best-effort
─────────────────┼───────────────────────────────────────────────────
L3 NETWORK      │ IP: logical addressing + routing
                │ ICMP: errors/diagnostics (ping, traceroute)
                │ OSPF: interior routing (Dijkstra)
                │ BGP: inter-AS routing (internet backbone)
                │ NAT: private↔public IP translation
─────────────────┼───────────────────────────────────────────────────
L2 DATA LINK    │ Ethernet: frames, MAC addressing
                │ ARP: IP → MAC resolution
                │ STP: loop prevention in switched networks
                │ Wi-Fi (802.11): CSMA/CA wireless
─────────────────┼───────────────────────────────────────────────────
L1 PHYSICAL     │ Ethernet cables, Fiber, Radio waves, Bits/Signals
═════════════════════════════════════════════════════════════════════

KEY PORTS TO MEMORIZE
═════════════════════════════════════════════════════════════════════
TCP 20/21 FTP │ TCP 22 SSH/SFTP  │ TCP 23 Telnet  │ TCP 25 SMTP
TCP 53 DNS    │ UDP 53 DNS       │ UDP 67/68 DHCP │ TCP 80 HTTP
TCP 110 POP3  │ TCP 143 IMAP     │ TCP 443 HTTPS  │ TCP 465 SMTPS
TCP 587 SMTP  │ TCP 993 IMAPS    │ TCP 995 POP3S  │ TCP 3306 MySQL
TCP 5432 PG   │ TCP 6379 Redis   │ TCP 27017 Mongo│ TCP 8080 Alt-HTTP
═════════════════════════════════════════════════════════════════════

TCP 3-WAY: SYN → SYN-ACK → ACK
TCP CLOSE:  FIN → ACK → FIN → ACK
DNS DORA:   Discover → Offer → Request → Acknowledge
ARP:        Who has X? → I have X (broadcast → unicast)
═════════════════════════════════════════════════════════════════════
```

---

*Prepared for technical interviews — covers all 7 OSI layers with protocols, internals, and comparisons.*
