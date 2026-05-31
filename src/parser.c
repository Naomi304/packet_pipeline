#include "parser.h"

#include <stdint.h>
#include <stddef.h>

static uint16_t read_u16_be(const uint8_t *data)
{
    return (uint16_t)((data[0] << 8) | data[1]);
}

PacketStatus parse_packet(Packet *packet, PacketStats *stats)
{
    if (packet == NULL || stats == NULL) {
        return PACKET_MALFORMED;
    }

    stats->total_packets++;
    packet->protocol = PROTO_UNKNOWN;
    packet->status = PACKET_OK;

    if (packet->length < ETHERNET_HEADER_SIZE + IPV4_MIN_HEADER_SIZE) {
        packet->status = PACKET_MALFORMED;
        stats->malformed_packets++;
        return PACKET_MALFORMED;
    }

    const uint8_t *ethernet = packet->data;
    uint16_t ethertype = read_u16_be(&ethernet[12]);

    if (ethertype != ETHERTYPE_IPV4) {
        packet->status = PACKET_UNSUPPORTED;
        stats->unsupported_packets++;
        return PACKET_UNSUPPORTED;
    }

    const uint8_t *ipv4 = packet->data + ETHERNET_HEADER_SIZE;

    uint8_t version = ipv4[0] >> 4;
    uint8_t ihl = ipv4[0] & 0x0F;
    size_t ipv4_header_length = (size_t)ihl * 4;

    if (version != 4 || ipv4_header_length < IPV4_MIN_HEADER_SIZE) {
        packet->status = PACKET_MALFORMED;
        stats->malformed_packets++;
        return PACKET_MALFORMED;
    }

    if (packet->length < ETHERNET_HEADER_SIZE + ipv4_header_length) {
        packet->status = PACKET_MALFORMED;
        stats->malformed_packets++;
        return PACKET_MALFORMED;
    }

    uint16_t ipv4_total_length = read_u16_be(&ipv4[2]);

    if (ipv4_total_length < ipv4_header_length) {
        packet->status = PACKET_MALFORMED;
        stats->malformed_packets++;
        return PACKET_MALFORMED;
    }

if (packet->length < (size_t)ETHERNET_HEADER_SIZE + (size_t)ipv4_total_length) {        packet->status = PACKET_MALFORMED;
        stats->malformed_packets++;
        return PACKET_MALFORMED;
    }

    uint8_t protocol = ipv4[9];
    size_t transport_offset = ETHERNET_HEADER_SIZE + ipv4_header_length;
    size_t transport_length = ipv4_total_length - ipv4_header_length;

    if (protocol == IPV4_PROTOCOL_TCP) {
        if (transport_length < TCP_MIN_HEADER_SIZE) {
            packet->status = PACKET_MALFORMED;
            stats->malformed_packets++;
            return PACKET_MALFORMED;
        }

        packet->protocol = PROTO_TCP;
        packet->status = PACKET_OK;
        stats->tcp_packets++;
        return PACKET_OK;
    }

    if (protocol == IPV4_PROTOCOL_UDP) {
        if (transport_length < UDP_HEADER_SIZE) {
            packet->status = PACKET_MALFORMED;
            stats->malformed_packets++;
            return PACKET_MALFORMED;
        }

        const uint8_t *udp = packet->data + transport_offset;
        uint16_t udp_length = read_u16_be(&udp[4]);

        if (udp_length < UDP_HEADER_SIZE || udp_length > transport_length) {
            packet->status = PACKET_MALFORMED;
            stats->malformed_packets++;
            return PACKET_MALFORMED;
        }

        packet->protocol = PROTO_UDP;
        packet->status = PACKET_OK;
        stats->udp_packets++;
        return PACKET_OK;
    }

    packet->status = PACKET_UNSUPPORTED;
    stats->unsupported_packets++;
    return PACKET_UNSUPPORTED;
}