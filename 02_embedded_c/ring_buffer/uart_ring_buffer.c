/**
 * UART Ring Buffer - Implementation
 *
 * TODO: Implement all functions. Pay attention to volatile correctness.
 *
 * Compile: gcc -Wall -Wextra -o test_uart uart_ring_buffer.c test_uart_ring_buffer.c
 */
#include "uart_ring_buffer.h"

void uart_buf_init(uart_buf_t *ub)
{
    /* TODO */
    (void)ub;
}

int uart_buf_isr_put(uart_buf_t *ub, uint8_t byte)
{
    /*
     * TODO: This runs in ISR context.
     * 1. Check if full: (head - tail) == UART_BUF_SIZE
     * 2. Write to buf[head & (UART_BUF_SIZE - 1)]
     * 3. Increment head
     *
     * Why this is safe without locks (single producer/consumer):
     * - Only ISR writes head
     * - Only main loop writes tail
     * - volatile ensures compiler doesn't cache stale values
     */
    (void)ub; (void)byte;
    return -1;
}

int uart_buf_read(uart_buf_t *ub, uint8_t *byte)
{
    /* TODO */
    (void)ub; (void)byte;
    return -1;
}

size_t uart_buf_available(const uart_buf_t *ub)
{
    /* TODO */
    (void)ub;
    return 0;
}

int uart_buf_read_line(uart_buf_t *ub, char *line_buf, size_t max_len)
{
    /*
     * TODO:
     * 1. Scan buffer for '\n' without consuming
     * 2. If found, copy bytes up to '\n' into line_buf
     * 3. Consume the '\n' as well
     * 4. Return length (excluding '\n')
     * 5. If no '\n' found, return -1
     */
    (void)ub; (void)line_buf; (void)max_len;
    return -1;
}
