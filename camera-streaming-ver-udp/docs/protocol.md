# UDP Protocol

Each frame is fragmented into multiple UDP packets.

Packet Header

| Field | Size |
|-------|------|
| Frame Number | 4 bytes |
| Packet Number | 2 bytes |
| Total Packets | 2 bytes |
| Payload Size | 2 bytes |

Maximum UDP payload:

```
1400 bytes
```

Receiver reconstructs the frame after all packets are received.
