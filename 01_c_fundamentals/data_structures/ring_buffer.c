/**
 * Ring Buffer - Implementation
 *
 * TODO: Implement all functions.
 *
 * Key insight: Use head & (size - 1) instead of head % size for wrapping
 * when size is a power of 2. This is much faster (single AND vs division).
 *
 * The buffer is empty when head == tail.
 * The buffer is full when (head - tail) == size.
 *
 * Compile: gcc -Wall -Wextra -o test_ringbuf ring_buffer.c test_ring_buffer.c
 */
#include "ring_buffer.h"

int ring_init(ring_buf_t *rb, uint8_t *buf, size_t size)
{
    /*
     * TODO:
     * 1. Check that size is a power of 2 (hint: size & (size-1) == 0)
     * 2. Initialize all fields
     */
    (void)rb; (void)buf; (void)size;
    return -1;
}

void ring_reset(ring_buf_t *rb)
{
    /* TODO */
    (void)rb;
}

int ring_is_empty(const ring_buf_t *rb)
{
    /* TODO */
    (void)rb;
    return 1;
}

int ring_is_full(const ring_buf_t *rb)
{
    /* TODO */
    (void)rb;
    return 0;
}

size_t ring_count(const ring_buf_t *rb)
{
    /* TODO */
    (void)rb;
    return 0;
}

size_t ring_free_space(const ring_buf_t *rb)
{
    /* TODO */
    (void)rb;
    return 0;
}

int ring_put(ring_buf_t *rb, uint8_t byte)
{
    /*
     * TODO:
     * 1. Check if full
     * 2. Write byte at buf[head & (size - 1)]
     * 3. Increment head
     */
    (void)rb; (void)byte;
    return -1;
}

int ring_get(ring_buf_t *rb, uint8_t *byte)
{
    /*
     * TODO:
     * 1. Check if empty
     * 2. Read byte from buf[tail & (size - 1)]
     * 3. Increment tail
     */
    (void)rb; (void)byte;
    return -1;
}

int ring_peek(const ring_buf_t *rb, uint8_t *byte)
{
    /* TODO: Like ring_get but don't advance tail */
    (void)rb; (void)byte;
    return -1;
}

size_t ring_write(ring_buf_t *rb, const uint8_t *data, size_t len)
{
    /* TODO: Write up to len bytes, return actual count written */
    (void)rb; (void)data; (void)len;
    return 0;
}

size_t ring_read(ring_buf_t *rb, uint8_t *data, size_t len)
{
    /* TODO: Read up to len bytes, return actual count read */
    (void)rb; (void)data; (void)len;
    return 0;
}
