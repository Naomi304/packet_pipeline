#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stddef.h>
#include <stdbool.h>
#include "packet.h"

#define RING_BUFFER_CAPACITY 8

typedef struct {
    Packet packets[RING_BUFFER_CAPACITY];
    size_t head;
    size_t tail;
    size_t count;
} RingBuffer;

void ring_buffer_init(RingBuffer *buffer);
bool ring_buffer_is_empty(const RingBuffer *buffer);
bool ring_buffer_is_full(const RingBuffer *buffer);
bool ring_buffer_enqueue(RingBuffer *buffer, const Packet *packet);
bool ring_buffer_dequeue(RingBuffer *buffer, Packet *packet);

#endif