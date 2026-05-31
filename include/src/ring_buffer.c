#include "ring_buffer.h"

void ring_buffer_init(RingBuffer *buffer)
{
    if (buffer == NULL) {
        return;
    }

    buffer->head = 0;
    buffer->tail = 0;
    buffer->count = 0;
}

bool ring_buffer_is_empty(const RingBuffer *buffer)
{
    return buffer == NULL || buffer->count == 0;
}

bool ring_buffer_is_full(const RingBuffer *buffer)
{
    return buffer != NULL && buffer->count == RING_BUFFER_CAPACITY;
}

bool ring_buffer_enqueue(RingBuffer *buffer, const Packet *packet)
{
    if (buffer == NULL || packet == NULL || ring_buffer_is_full(buffer)) {
        return false;
    }

    buffer->packets[buffer->tail] = *packet;
    buffer->tail = (buffer->tail + 1) % RING_BUFFER_CAPACITY;
    buffer->count++;

    return true;
}

bool ring_buffer_dequeue(RingBuffer *buffer, Packet *packet)
{
    if (buffer == NULL || packet == NULL || ring_buffer_is_empty(buffer)) {
        return false;
    }

    *packet = buffer->packets[buffer->head];
    buffer->head = (buffer->head + 1) % RING_BUFFER_CAPACITY;
    buffer->count--;

    return true;
}