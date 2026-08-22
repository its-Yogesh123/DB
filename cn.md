

# Peering Point
In the internet world, peering is when two independent networks agree to connect directly and exchange traffic with each other



- The Setup: Netflix has massive servers full of movies. Comcast (an ISP) has millions of customers who want to watch those movies.

- The Problem: If Netflix sends petabytes of video data through a third-party middleman network, they have to pay massive transit fees.

- The Peering Agreement: Netflix and Comcast agree to a "settlement-free peering" arrangement. They agree that it is in both of their best interests to connect directly.

- The Peering Point: Inside a massive data center (an IXP), Netflix physically plugs a fiber optic cable from their router directly into Comcast's router.

`When you bypass the shared IXP infrastructure to connect directly to another network, it is called *Private Peering*`

# DDL

## LL Layer
- Parity
- CRC
- Checksum
- Noiselees => Simple Send 
- Stop and wait ARQ (Automatic Repeat request) : Repeat after timeout (if ack not received)
- GB-N : Sliding window + Order + Highest ACK
- SR (Selective Repeat) : Independent ACK

## MAC Layer

> ALOHA is a random access MAC (Medium Access Control) protocol used when multiple devices share the same communication channel.
- Random Access Control (any one can send)
    - ALOHA : Send whenever you have data. If a collision happens, wait for a random time and retransmit.
    - CSMA CA (Carrier Sense Multiple Access) First listen then send
    - CSMA CD (In wireless) If both devices detect the collision. They stop transmitting and wait for a random backoff time before trying again.
- Control Access Control (who havce control can send)
    - Polling (Master Slave Architechture)
    - Reservation
    - Token Pasing
- Channelization Access Control
    - FDMA
    - TDMA
    - CDMA


## Framing
> Packet only know to IP Network layed DLL see them as raw bits so it encapsulated accordingly

- Types of Framing (How boundaries implimented):
    - Bytes Stuffing
    - Bit Stuffig


## Addressing

> For each Devive NIC assign a unique Physical/MAC Address (for local networking)

# Network Layer


## NAT 
Multiple Private IP => 1 Public IP  <--> Internet
- NAT is a protocol implemented on routers and firewalls that modifies network address information in the IP headers of packets while they are in transit.

> 10.0.0.0

> 192.168.0.0

- now multiple devices can have exact same IP bu thtese will be private
- NAT Forwarding Tabl

## Default Gateway 
- If address not in local network packet go to default Gateway
### Why NAT

# Protocols

## NLP

### DHCP
## DLL

### ARP 
`FF:FF:FF:FF - ARP Request`
### IGMP 

# Devices

## Hub - Physical Layer Device
- Multiport repeater
- ALL devices use same bandwidth - CSMA-CD

## Switch - Layer-2 Device - DLL
- Bridge is older version of this
- Smarter the `hub`
- Forward frames not blindly to every connection but acc to MAC Address
- Have `MAC Table` => Map Device's Hardware PORT with MAC

## Router => Network Layer Device
