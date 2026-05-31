#include <stdio.h>
#include <string.h>

#include "packet.h"
#include "stats.h"
#include "parser.h"
#include "ring_buffer.h"

static void make_udp_packet(Packet *packet)
{
    memset(packet, 0, sizeof(Packet));

    packet->length = 14 + 20 + 8;

    packet->data[12] = 0x08;
    packet->data[13] = 0x00;

    packet->data[14] = 0x45;
    packet->data[16] = 0x00;
    packet->data[17] = 28;
    packet->data[23] = 17;

    packet->data[14 + 20 + 4] = 0x00;
    packet->data[14 + 20 + 5] = 0x08;
}

int main(void)
{
    PacketStats stats;
    RingBuffer queue;
    Packet packet;
    Packet processed;

    stats_init(&stats);
    ring_buffer_init(&queue);

    make_udp_packet(&packet);

    if (!ring_buffer_enqueue(&queue, &packet)) {
        stats.dropped_packets++;
        printf("Packet dropped: queue full\n");
    }

    while (ring_buffer_dequeue(&queue, &processed)) {
        PacketStatus status = parse_packet(&processed, &stats);

        if (status == PACKET_OK) {
            printf("Packet parsed successfully\n");
        } else {
            printf("Packet failed parsing with status %d\n", status);
        }
    }

    stats_print(&stats);

    return 0;
}