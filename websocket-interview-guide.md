# 🔌 WebSocket Protocol — Complete Interview Guide

> A deep-dive into WebSocket: what it is, why it exists, how it works, and how it compares to HTTP/HTTPS.

---

## 📌 Table of Contents

1. [What is WebSocket?](#1-what-is-websocket)
2. [Why WebSocket? (The Problem it Solves)](#2-why-websocket-the-problem-it-solves)
3. [How WebSocket Works](#3-how-websocket-works)
   - [The Handshake](#31-the-handshake)
   - [Data Framing](#32-data-framing)
   - [Connection Lifecycle](#33-connection-lifecycle)
4. [WebSocket vs HTTP/HTTPS](#4-websocket-vs-httphttps)
5. [WebSocket vs Other Real-Time Technologies](#5-websocket-vs-other-real-time-technologies)
6. [WebSocket Security](#6-websocket-security)
7. [Common Use Cases](#7-common-use-cases)
8. [Limitations of WebSocket](#8-limitations-of-websocket)
9. [Key Interview Questions & Answers](#9-key-interview-questions--answers)
10. [Quick Reference Cheat Sheet](#10-quick-reference-cheat-sheet)

---

## 1. What is WebSocket?

**WebSocket** is a **communication protocol** that provides a **full-duplex, bidirectional, persistent** communication channel over a **single TCP connection**.

- Standardized by **IETF as RFC 6455** (2011)
- Runs over **TCP** (just like HTTP)
- Uses its own URL scheme: `ws://` (plain) and `wss://` (secure, over TLS)
- Defined as a **living standard** by the **WHATWG** for browsers

```
Client  <──────────────────────────>  Server
         Persistent, Full-Duplex TCP
         (Both can send at any time)
```

### Key Characteristics

| Property | Value |
|---|---|
| Protocol | TCP-based |
| Communication | Full-duplex (bidirectional) |
| Connection | Persistent (long-lived) |
| Initiated by | Client (via HTTP Upgrade) |
| URL Scheme | `ws://` / `wss://` |
| Default Port | 80 (`ws://`) / 443 (`wss://`) |
| RFC | RFC 6455 |

---

## 2. Why WebSocket? (The Problem it Solves)

### The Problem with HTTP for Real-Time Apps

HTTP was designed as a **request-response** protocol — the client asks, the server answers. The connection then **closes**. This creates serious problems for real-time applications:

```
HTTP Request-Response Model:

Client ──── GET /messages ────► Server
Client ◄─── 200 OK (data) ──── Server
          [Connection Closed]

Client ──── GET /messages ────► Server   ← must ask AGAIN
Client ◄─── 200 OK (data) ──── Server
          [Connection Closed]
```

### Old Hacks for Real-Time (Before WebSocket)

Before WebSocket, developers used these workarounds, all of which had significant drawbacks:

#### 1. Short Polling
```
Client asks every N seconds: "Any new data?"
- Lots of unnecessary requests (even when nothing changed)
- High latency, not truly real-time
- Wastes bandwidth & server resources
```

#### 2. Long Polling
```
Client sends request → Server HOLDS it open until data is available → responds → client immediately sends another request

- Better than short polling but still high overhead
- Half-duplex (only server→client push)
- Complex to implement correctly (timeouts, reconnects)
```

#### 3. Server-Sent Events (SSE)
```
- Server can push data to client over HTTP
- BUT: unidirectional (server → client only)
- Client can't easily send back data on the same connection
```

### WebSocket Solution

```
Client ──── HTTP Upgrade Request ────► Server
Client ◄─── 101 Switching Protocols ── Server
         [Connection STAYS OPEN]
         
Client ──────── send message ────────► Server   ← anytime!
Client ◄─────── receive message ────── Server   ← anytime!
Client ──────── send message ────────► Server
Client ◄─────── receive message ────── Server
         ...connection persists...
```

---

## 3. How WebSocket Works

### 3.1 The Handshake

WebSocket **starts as an HTTP request** and then **upgrades** to the WebSocket protocol. This is called the **opening handshake**.

#### Step 1: Client Sends HTTP Upgrade Request

```http
GET /chat HTTP/1.1
Host: server.example.com
Upgrade: websocket
Connection: Upgrade
Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==
Sec-WebSocket-Version: 13
Origin: http://example.com
```

Key Headers:
- `Upgrade: websocket` — requests protocol switch
- `Connection: Upgrade` — signals connection upgrade
- `Sec-WebSocket-Key` — random base64 key for security challenge
- `Sec-WebSocket-Version: 13` — WebSocket version (always 13)

#### Step 2: Server Responds with 101

```http
HTTP/1.1 101 Switching Protocols
Upgrade: websocket
Connection: Upgrade
Sec-WebSocket-Accept: s3pPLMBiTxaQ9kYGzzhZRbK+xOo=
```

Key Headers:
- `101 Switching Protocols` — confirms the upgrade
- `Sec-WebSocket-Accept` — server's response to the security challenge

> **How `Sec-WebSocket-Accept` is computed:**
> ```
> accept = Base64( SHA1( clientKey + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11" ) )
> ```
> The magic GUID `258EAFA5...` is hardcoded in the RFC spec.

#### Step 3: Connection Established

After the 101 response, **HTTP is no longer used**. The TCP connection is now a WebSocket connection.

```
            HTTP Handshake Phase          WebSocket Frames Phase
Timeline:   GET + Upgrade request  ──►   ws:// messages
            101 Switching Proto           (persistent TCP)
```

---

### 3.2 Data Framing

Once connected, data is sent as **frames** (not HTTP). WebSocket has its own lightweight binary framing format.

#### Opcodes (Frame Types)

| Opcode | Hex | Meaning |
|--------|-----|---------|
| `0x0` | 0 | Continuation frame |
| `0x1` | 1 | Text frame (UTF-8) |
| `0x2` | 2 | Binary frame |
| `0x8` | 8 | Connection close |
| `0x9` | 9 | Ping |
| `0xA` | 10 | Pong |

> **Masking**: All frames sent from **client → server** MUST be masked (XOR with a random 4-byte key). Server → client frames are NOT masked. This prevents cache-poisoning attacks on intermediaries.

---

### 3.3 Connection Lifecycle

```
CONNECTING ──► OPEN ──────────────────► CLOSING ──► CLOSED
    │           │                          │
  HTTP         Full duplex              Close frame
  Upgrade       exchange                 sent/rcvd
```

#### States
| State | readyState | Description |
|-------|-----------|-------------|
| CONNECTING | 0 | Handshake in progress |
| OPEN | 1 | Connection established, data can flow |
| CLOSING | 2 | Close handshake initiated |
| CLOSED | 3 | Connection closed |

#### Closing Handshake
```
Either side sends: Close frame (opcode 0x8) with a status code
Other side responds: Close frame
TCP connection is then closed
```

Common Close Codes:
| Code | Meaning |
|------|---------|
| 1000 | Normal closure |
| 1001 | Going away (page navigation) |
| 1002 | Protocol error |
| 1003 | Unsupported data |
| 1006 | Abnormal closure (no close frame) |
| 1011 | Server error |

#### Ping/Pong (Heartbeat)
```
Server ──── Ping (opcode 0x9) ────► Client
Server ◄─── Pong (opcode 0xA) ──── Client

- Used to keep connection alive
- Detect dead connections
- Pong can also be sent unsolicited
```

---

## 4. WebSocket vs HTTP/HTTPS

### Side-by-Side Comparison

| Feature | HTTP/HTTPS | WebSocket (`ws`/`wss`) |
|---|---|---|
| **Communication Model** | Request-Response (half-duplex) | Full-duplex (bidirectional) |
| **Connection** | Short-lived (closed after response) | Persistent (stays open) |
| **Who initiates messages** | Only client | Both client AND server |
| **Protocol** | Application-layer (over TCP) | Application-layer (over TCP, after HTTP upgrade) |
| **Overhead per message** | High (full HTTP headers ~200-800 bytes) | Very low (2-10 bytes frame header) |
| **Latency** | Higher (new connection each time) | Lower (reuses persistent connection) |
| **URL Scheme** | `http://` / `https://` | `ws://` / `wss://` |
| **Default Port** | 80 / 443 | 80 / 443 (same!) |
| **Stateless/Stateful** | Stateless | Stateful |
| **Caching** | Supported | Not applicable |
| **Firewall Friendly** | Yes | Yes (uses same ports as HTTP) |
| **Browser Support** | Universal | All modern browsers |
| **Real-time Push** | No (requires polling) | Yes, native |
| **Security** | TLS via HTTPS | TLS via WSS |

### Header Overhead Example

```
HTTP request for 10-byte payload:
GET /data HTTP/1.1\r\n              ← 17 bytes
Host: example.com\r\n              ← 18 bytes
Connection: keep-alive\r\n         ← 22 bytes
Accept: */*\r\n                    ← 13 bytes
...more headers...                 ← ~300 bytes total
10-byte-payload
Total: ~310+ bytes for 10 bytes of data

WebSocket frame for 10-byte payload:
[FIN=1, opcode=text] [length=10] [mask] [payload]
Total: ~16 bytes for 10 bytes of data  ← ~20x less overhead!
```

### Connection Model Diagram

```
HTTP/HTTPS:
Client ──req──► Server ──res──► [closed]
Client ──req──► Server ──res──► [closed]   ← new TCP each time
Client ──req──► Server ──res──► [closed]

WebSocket:
Client ──── upgrade ────► Server
         [connection open]
Client ──── msg ─────────► Server
Client ◄─── msg ────────── Server
Client ──── msg ─────────► Server
Client ◄─── msg ────────── Server
         [connection persists...]
```

---

## 5. WebSocket vs Other Real-Time Technologies

| Technology | Direction | Protocol | Complexity | Best For |
|---|---|---|---|---|
| **Short Polling** | Client→Server asks | HTTP | Low | Simple, infrequent updates |
| **Long Polling** | Server push (per request) | HTTP | Medium | Moderate real-time needs |
| **SSE (Server-Sent Events)** | Server→Client only | HTTP | Low | Notifications, feeds |
| **WebSocket** | Bidirectional | WS (TCP) | Medium | Chat, gaming, collaboration |
| **WebRTC** | Peer-to-Peer | UDP/DTLS | High | Video/audio, P2P data |
| **gRPC Streaming** | Bidirectional | HTTP/2 | High | Microservices, APIs |

### When to Use What?

```
Need real-time?
    │
    ├── Server → Client only?
    │       └── YES → Use SSE (simpler, HTTP-based, auto-reconnect)
    │
    └── Bidirectional?
            ├── Chat / Gaming / Collaborative tools → WebSocket
            ├── Video/Audio calls → WebRTC
            └── Microservice streaming → gRPC
```

---

## 6. WebSocket Security

### Using WSS (WebSocket Secure)

`wss://` = WebSocket over TLS (same as HTTPS is HTTP over TLS)

```
ws://   → plain text, interceptable
wss://  → encrypted with TLS, same as HTTPS
```

> **Always use `wss://` in production!**

### Security Concerns & Mitigations

#### 1. Origin Validation
```javascript
// Server should check the Origin header during handshake
// to prevent Cross-Site WebSocket Hijacking (CSWSH)
if (request.headers.origin !== 'https://yourdomain.com') {
    reject(); // don't upgrade
}
```

#### 2. Authentication
- WebSocket handshake is HTTP → send auth token in:
  - Query param: `wss://api.example.com/ws?token=xyz`
  - Cookie (sent automatically with handshake)
  - First message after connection (custom auth message)

#### 3. Cross-Site WebSocket Hijacking (CSWSH)
- Similar to CSRF but for WebSockets
- Attacker's page connects to your WS server using victim's cookies
- **Mitigation**: Always validate `Origin` header on server

#### 4. Denial of Service
- Each open WebSocket = server resource consumed
- **Mitigation**: Rate limiting, max connection limits, timeouts

#### 5. Message Validation
- Always validate and sanitize incoming messages
- Treat WebSocket data as untrusted user input

---

## 7. Common Use Cases

| Use Case | Why WebSocket? |
|---|---|
| **Chat Applications** | Real-time message delivery, typing indicators |
| **Live Sports Scores** | Score updates pushed instantly |
| **Stock / Crypto Tickers** | High-frequency price updates |
| **Online Gaming** | Low-latency bidirectional game state sync |
| **Collaborative Editing** | Google Docs-style real-time sync |
| **Live Notifications** | Push alerts without polling |
| **IoT Dashboards** | Sensor data streaming |
| **Video/Audio Signaling** | WebRTC signaling layer |
| **Live Customer Support** | Chat widgets |
| **Multiplayer Drawing** | Figma-style collaborative tools |

---

## 8. Limitations of WebSocket

1. **Not RESTful** — No standard request/response pattern; harder to debug with standard tools
2. **Stateful** — Servers must track connections; harder to scale horizontally (needs sticky sessions or pub/sub like Redis)
3. **No built-in reconnection** — If connection drops, client must implement reconnect logic
4. **Proxies & Firewalls** — Some older/corporate proxies don't support WebSocket (mitigated by using port 443)
5. **No multiplexing** — Unlike HTTP/2, one WebSocket = one connection (no multiple streams)
6. **Overhead of persistent connections** — Memory/resource cost per connection on server
7. **Mobile battery drain** — Persistent connection = radio stays active = battery consumption
8. **Not cacheable** — Dynamic nature means no caching benefits

---

## 9. Key Interview Questions & Answers

### Q1: What is WebSocket and how is it different from HTTP?

> **Answer:** WebSocket is a protocol that provides full-duplex, persistent, bidirectional communication over a single TCP connection. Unlike HTTP which is stateless and follows a request-response model (client always initiates), WebSocket allows both client and server to send messages at any time after the initial handshake. It starts as an HTTP connection that upgrades to WebSocket via the `101 Switching Protocols` response.

---

### Q2: How does the WebSocket handshake work?

> **Answer:** The client sends an HTTP GET request with special headers: `Upgrade: websocket`, `Connection: Upgrade`, and a `Sec-WebSocket-Key` (random base64 value). The server validates this and responds with `101 Switching Protocols` and a `Sec-WebSocket-Accept` header (computed as `Base64(SHA1(key + magic_GUID))`). After this, the TCP connection is repurposed as a WebSocket channel and HTTP is no longer used.

---

### Q3: Why does WebSocket use the HTTP upgrade mechanism instead of a new port?

> **Answer:** Using HTTP's upgrade mechanism lets WebSocket use ports 80 and 443 (same as HTTP/HTTPS), making it firewall-friendly and compatible with existing infrastructure. A completely new port would often be blocked by enterprise firewalls.

---

### Q4: What is masking in WebSocket and why is it required?

> **Answer:** Masking is XOR-encoding the payload with a random 4-byte key. The RFC requires all client-to-server frames to be masked. This prevents cache-poisoning attacks where an attacker could craft WebSocket frames that look like valid HTTP responses to intermediate proxies/caches, causing them to cache malicious content.

---

### Q5: How would you scale WebSocket servers?

> **Answer:**
> - **Sticky Sessions (Session Affinity)**: Load balancer routes all connections from a client to the same server instance.
> - **Pub/Sub Broker**: Use Redis Pub/Sub or a message queue (Kafka, RabbitMQ) so any server instance can broadcast to all connected clients.
> - **Horizontal Scaling**: Use a dedicated WebSocket gateway (e.g., Socket.io with Redis adapter, or AWS API Gateway WebSocket).
> - **Stateless design**: Move connection state to an external store.

---

### Q6: WebSocket vs SSE — when would you choose one over the other?

> **Answer:**
> - **Use SSE** when you only need server-to-client push (news feeds, notifications, stock tickers you only display). SSE is simpler, works over plain HTTP/2, supports automatic reconnection natively, and is easier to load balance (stateless HTTP).
> - **Use WebSocket** when you need true bidirectional communication (chat, gaming, collaborative tools) where the client also needs to send data frequently and real-time.

---

### Q7: What happens when a WebSocket connection drops unexpectedly?

> **Answer:** The `readyState` becomes `CLOSED` (3). The `onclose` event fires with code `1006` (abnormal closure — no close frame was sent). The application is responsible for implementing reconnection logic (typically with exponential backoff). Libraries like `reconnecting-websocket` handle this automatically.

---

### Q8: What is a Ping/Pong frame and why is it used?

> **Answer:** Ping (opcode 0x9) and Pong (opcode 0xA) are control frames used as a heartbeat mechanism. The server (or client) sends a Ping, and the other side must respond with a Pong. This serves two purposes: (1) keeps the connection alive through NAT/proxy timeouts, (2) detects dead connections (if no Pong received, close the connection).

---

### Q9: Is WebSocket secure? What is CSWSH?

> **Answer:** WebSocket can be secured using `wss://` (WebSocket over TLS). **Cross-Site WebSocket Hijacking (CSWSH)** is a vulnerability similar to CSRF where an attacker's malicious page establishes a WebSocket connection to a legitimate server using the victim's cookies. The mitigation is to always validate the `Origin` header during the handshake and reject connections from untrusted origins.

---

### Q10: Can WebSocket work over HTTP/2?

> **Answer:** Not directly. HTTP/2 has its own multiplexing mechanism and doesn't support the standard WebSocket upgrade. However, **RFC 8441** defines "Bootstrapping WebSockets with HTTP/2" which allows WebSocket-over-HTTP/2 using HTTP/2's `CONNECT` method and stream mechanism. Browser support is still growing. Alternatively, HTTP/2 server push or gRPC streaming can be used as alternatives.

---

## 10. Quick Reference Cheat Sheet

```
WEBSOCKET CHEAT SHEET
─────────────────────────────────────────────────────────────────
WHAT:    Full-duplex, persistent, bidirectional TCP protocol
RFC:     RFC 6455 (2011)
URL:     ws:// (port 80)  |  wss:// (port 443, TLS)
─────────────────────────────────────────────────────────────────
HANDSHAKE:
  Client → HTTP GET + "Upgrade: websocket"
  Server → "101 Switching Protocols"
  Key verification: Base64(SHA1(key + GUID))
─────────────────────────────────────────────────────────────────
FRAMES:
  Text (0x1) | Binary (0x2) | Ping (0x9) | Pong (0xA)
  Close (0x8) | Continuation (0x0)
  Client→Server: MUST be masked
  Server→Client: NOT masked
─────────────────────────────────────────────────────────────────
STATES:  CONNECTING(0) → OPEN(1) → CLOSING(2) → CLOSED(3)
─────────────────────────────────────────────────────────────────
VS HTTP:
  HTTP  = stateless, req/res, client-only initiation
  WS    = stateful, persistent, both sides initiate
─────────────────────────────────────────────────────────────────
USE CASES:  Chat, Gaming, Collab tools, Live prices, IoT
SECURITY:   Validate Origin, use wss://, auth on handshake
SCALING:    Sticky sessions OR pub/sub (Redis)
─────────────────────────────────────────────────────────────────
```

### Browser API Quick Reference

```javascript
// Creating a connection
const ws = new WebSocket('wss://api.example.com/socket');

// Event handlers
ws.onopen    = (event) => { console.log('Connected!'); };
ws.onmessage = (event) => { console.log('Received:', event.data); };
ws.onerror   = (event) => { console.error('Error:', event); };
ws.onclose   = (event) => { console.log('Closed:', event.code, event.reason); };

// Sending data
ws.send('Hello, Server!');                          // text
ws.send(JSON.stringify({ type: 'chat', msg: 'Hi' })); // JSON
ws.send(new ArrayBuffer(8));                        // binary

// Checking state
console.log(ws.readyState); // 0=CONNECTING, 1=OPEN, 2=CLOSING, 3=CLOSED

// Closing
ws.close(1000, 'Normal closure');
```

---

*Prepared for technical interviews — covers protocol internals, security, scaling, and practical usage.*
