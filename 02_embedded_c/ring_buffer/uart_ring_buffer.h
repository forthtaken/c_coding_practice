/**
 * UART Ring Buffer - Realistic Embedded Interview Scenario
 *
 * Simulate a UART peripheral with ISR-driven receive and
 * main-loop processing. This tests your understanding of:
 * - volatile usage
 * - ISR design
 * - Ring buffer in an interrupt context
 * - Critical section handling
 *
 * Interview question: "Design a UART receive buffer that handles
 * data from an interrupt handler and is consumed by main loop."
 */
#ifndef UART_RING_BUFFER_H
#define UART_RING_BUFFER_H

#include <stdint.h>
#include <stddef.h>

#define UART_BUF_SIZE  256  /* Must be power of 2 */

typedef struct {
    volatile uint8_t  buf[UART_BUF_SIZE];
    volatile size_t   head;  /* Written by ISR */
    volatile size_t   tail;  /* Read by main loop */
} uart_buf_t;

/*
 * Initialize the UART buffer.
 */
void uart_buf_init(uart_buf_t *ub);

/*
 * Called from UART ISR to store a received byte.
 * Returns 0 on success, -1 if buffer full (data lost).
 *
 * IMPORTANT: This runs in interrupt context!
 * - Must be as fast as possible
 * - Cannot call malloc, printf, etc.
 * - Must be safe for concurrent access with uart_buf_read
 *
 * Q: Why is volatile needed here?
 * Q: Do we need a memory barrier?
 */
int uart_buf_isr_put(uart_buf_t *ub, uint8_t byte);

/*
 * Called from main loop to read one byte.
 * Returns 0 on success, -1 if buffer empty.
 *
 * This is safe to call concurrently with uart_buf_isr_put
 * because head is only written by ISR and tail only by main loop.
 * (Single producer, single consumer pattern)
 */
int uart_buf_read(uart_buf_t *ub, uint8_t *byte);

/*
 * Return number of bytes available for reading.
 */
size_t uart_buf_available(const uart_buf_t *ub);

/*
 * Read a line (up to '\n') from the buffer.
 * Returns the length of the line (excluding '\n'), or -1 if no complete line.
 * line_buf must be at least max_len bytes.
 */
int uart_buf_read_line(uart_buf_t *ub, char *line_buf, size_t max_len);

#endif /* UART_RING_BUFFER_H */
