#ifndef PARSER_H
#define PARSER_H

#include "packet.h"
#include "stats.h"

#define ETHERNET_HEADER_SIZE 14
#define IPV4_MIN_HEADER_SIZE 20
#define TCP_MIN_HEADER_SIZE 20
#define UDP_HEADER_SIZE 8

#define ETHERTYPE_IPV4 0x0800

#define IPV4_PROTOCOL_TCP 6
#define IPV4_PROTOCOL_UDP 17

PacketStatus parse_packet(Packet *packet, PacketStats *stats);

#endif