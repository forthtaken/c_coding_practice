/**
 * Ring Buffer (Circular Buffer) - Critical Embedded Data Structure
 *
 * Ring buffers are THE most important data structure in embedded systems.
 * Used for UART buffers, DMA, audio, sensor data, logging, IPC, etc.
 *
 * This implementation uses a power-of-2 size for efficient modulo via bitmask.
 */
#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t *buf;       /* Pointer to the underlying buffer */
    size_t   size;      /* Buffer size (must be power of 2) */
    size_t   head;      /* Write index */
    size_t   tail;      /* Read index */
} ring_buf_t;

/*
 * Initialize the ring buffer.
 * buf: pre-allocated buffer
 * size: must be a power of 2
 * Returns 0 on success, -1 if size is not power of 2.
 */
int ring_init(ring_buf_t *rb, uint8_t *buf, size_t size);

/* Reset the ring buffer to empty */
void ring_reset(ring_buf_t *rb);

/* Return 1 if empty, 0 otherwise */
int ring_is_empty(const ring_buf_t *rb);

/* Return 1 if full, 0 otherwise */
int ring_is_full(const ring_buf_t *rb);

/* Return number of bytes currently stored */
size_t ring_count(const ring_buf_t *rb);

/* Return number of free bytes */
size_t ring_free_space(const ring_buf_t *rb);

/*
 * Write one byte. Returns 0 on success, -1 if full.
 */
int ring_put(ring_buf_t *rb, uint8_t byte);

/*
 * Read one byte. Returns 0 on success, -1 if empty.
 * The byte is stored in *byte.
 */
int ring_get(ring_buf_t *rb, uint8_t *byte);

/*
 * Peek at the next byte without removing it.
 * Returns 0 on success, -1 if empty.
 */
int ring_peek(const ring_buf_t *rb, uint8_t *byte);

/*
 * Write multiple bytes. Returns number of bytes actually written.
 */
size_t ring_write(ring_buf_t *rb, const uint8_t *data, size_t len);

/*
 * Read multiple bytes. Returns number of bytes actually read.
 */
size_t ring_read(ring_buf_t *rb, uint8_t *data, size_t len);

#endif /* RING_BUFFER_H */
