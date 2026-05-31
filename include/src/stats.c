#include <stdio.h>
#include "stats.h"

void stats_init(PacketStats *stats)
{
    if (stats == NULL) {
        return;
    }

    stats->total_packets = 0;
    stats->tcp_packets = 0;
    stats->udp_packets = 0;
    stats->malformed_packets = 0;
    stats->dropped_packets = 0;
    stats->unsupported_packets = 0;
}

void stats_print(const PacketStats *stats)
{
    if (stats == NULL) {
        return;
    }

    printf("\n==== Runtime Statistics ====\n");
    printf("Total Packets:       %llu\n", (unsigned long long)stats->total_packets);
    printf("TCP Packets:         %llu\n", (unsigned long long)stats->tcp_packets);
    printf("UDP Packets:         %llu\n", (unsigned long long)stats->udp_packets);
    printf("Malformed Packets:   %llu\n", (unsigned long long)stats->malformed_packets);
    printf("Dropped Packets:     %llu\n", (unsigned long long)stats->dropped_packets);
    printf("Unsupported Packets: %llu\n", (unsigned long long)stats->unsupported_packets);
}