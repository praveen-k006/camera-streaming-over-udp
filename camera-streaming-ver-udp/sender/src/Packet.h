#ifndef PACKET_H
#define PACKET_H

#include <stdint.h>

#define UDP_PAYLOAD_SIZE 1400

typedef struct
{
    uint32_t frameNumber;
    uint16_t packetNumber;
    uint16_t totalPackets;
    uint16_t payloadSize;
} PacketHeader;

#endif
