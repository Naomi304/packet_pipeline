#ifndef PACKET_H
#define PACKET_H

#include <stdint.h>
#include <stddef.h>

#define MAX_PACKET_SIZE 1500

typedef enum {
    PACKET_OK = 0,
    PACKET_MALFORMED,
    PACKET_UNSUPPORTED,
    PACKET_DROPPED
} PacketStatus;

typedef enum {
    PROTO_UNKNOWN = 0,
    PROTO_TCP,
    PROTO_UDP
} PacketProtocol;

typedef struct {
    uint8_t data[MAX_PACKET_SIZE];
    size_t length;
    PacketProtocol protocol;
    PacketStatus status;
} Packet;

#endif