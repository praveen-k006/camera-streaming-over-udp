#include "UdpSender.h"
#include "Packet.h"

#include <stdio.h>
#include <string.h>

#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

static int sock = -1;
static struct sockaddr_in destAddr;

static uint32_t frameNumber = 0;

int UdpSender_init(const char *ip, int port)
{
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0)
    {
        perror("socket");
        return -1;
    }
    int buf = 8*1024*1024;
    setsockopt(sock,
    		SOL_SOCKET,
			SO_SNDBUF,
			&buf,
			sizeof(buf));
    memset(&destAddr,0,sizeof(destAddr));

    /* Increase UDP send buffer */


    destAddr.sin_family = AF_INET;
    destAddr.sin_port = htons(port);
    destAddr.sin_addr.s_addr = inet_addr(ip);

    printf("UDP Sender initialized (%s:%d)\n", ip, port);

    return 0;
}

void UdpSender_send(const void *data, size_t size)
{
    if (sock < 0)
        return;

    int ret = sendto(sock,
                     data,
                     size,
                     0,
                     (struct sockaddr *)&destAddr,
                     sizeof(destAddr));

    if (ret < 0)
    {
        perror("sendto");
    }
}

void UdpSender_sendFrame(const Frame *frame)
{
    uint32_t currentFrame = frameNumber++;

    uint16_t totalPackets =
        (frame->size + UDP_PAYLOAD_SIZE - 1) / UDP_PAYLOAD_SIZE;

    unsigned char packet[sizeof(PacketHeader) + UDP_PAYLOAD_SIZE];
/*  used for testing Ethernet d rate
    printf("Sending frame %u (%u packets)\n",
           currentFrame,
           totalPackets);
*/
    for (uint16_t i = 0; i < totalPackets; i++)
    {
        PacketHeader header;

        header.frameNumber = currentFrame;
        header.packetNumber = i;
        header.totalPackets = totalPackets;

        size_t offset = (size_t)i * UDP_PAYLOAD_SIZE;

        size_t remaining = frame->size - offset;

        header.payloadSize =
            (remaining > UDP_PAYLOAD_SIZE)
                ? UDP_PAYLOAD_SIZE
                : (uint16_t)remaining;

        memcpy(packet,
               &header,
               sizeof(PacketHeader));

        memcpy(packet + sizeof(PacketHeader),
               frame->data + offset,
               header.payloadSize);

        UdpSender_send(packet,
                       sizeof(PacketHeader) + header.payloadSize);
        usleep(0);
    }
}


void UdpSender_close(void)
{
    if (sock >= 0)
    {
        close(sock);
        sock = -1;
    }
}
