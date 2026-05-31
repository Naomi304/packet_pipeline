#ifndef STATS_H
#define STATS_H

#include <stdint.h>

typedef struct {
    uint64_t total_packets;
    uint64_t tcp_packets;
    uint64_t udp_packets;
    uint64_t malformed_packets;
    uint64_t dropped_packets;
    uint64_t unsupported_packets;
} PacketStats;

void stats_init(PacketStats *stats);
void stats_print(const PacketStats *stats);

#endif