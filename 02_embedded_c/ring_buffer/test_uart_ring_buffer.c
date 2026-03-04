/**
 * Test suite for UART ring buffer.
 * Compile: gcc -Wall -Wextra -o test_uart uart_ring_buffer.c test_uart_ring_buffer.c
 */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "uart_ring_buffer.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_basic(void)
{
    TEST("basic_put_read");
    uart_buf_t ub;
    uart_buf_init(&ub);

    assert(uart_buf_isr_put(&ub, 'H') == 0);
    assert(uart_buf_isr_put(&ub, 'i') == 0);
    assert(uart_buf_available(&ub) == 2);

    uint8_t b;
    assert(uart_buf_read(&ub, &b) == 0); assert(b == 'H');
    assert(uart_buf_read(&ub, &b) == 0); assert(b == 'i');
    assert(uart_buf_read(&ub, &b) == -1); /* empty */
    PASS(); tests_passed++; tests_total++;
}

static void test_full(void)
{
    TEST("full_buffer");
    uart_buf_t ub;
    uart_buf_init(&ub);

    for (int i = 0; i < UART_BUF_SIZE; i++)
        assert(uart_buf_isr_put(&ub, (uint8_t)i) == 0);

    assert(uart_buf_isr_put(&ub, 0xFF) == -1); /* full */
    assert(uart_buf_available(&ub) == UART_BUF_SIZE);

    uint8_t b;
    for (int i = 0; i < UART_BUF_SIZE; i++) {
        assert(uart_buf_read(&ub, &b) == 0);
        assert(b == (uint8_t)i);
    }
    PASS(); tests_passed++; tests_total++;
}

static void test_read_line(void)
{
    TEST("read_line");
    uart_buf_t ub;
    uart_buf_init(&ub);

    const char *msg = "AT+OK\n";
    for (int i = 0; msg[i]; i++)
        uart_buf_isr_put(&ub, (uint8_t)msg[i]);

    char line[64];
    int len = uart_buf_read_line(&ub, line, sizeof(line));
    assert(len == 5);
    assert(strcmp(line, "AT+OK") == 0);

    /* No more complete lines */
    assert(uart_buf_read_line(&ub, line, sizeof(line)) == -1);
    PASS(); tests_passed++; tests_total++;
}

static void test_multiple_lines(void)
{
    TEST("multiple_lines");
    uart_buf_t ub;
    uart_buf_init(&ub);

    const char *msgs = "line1\nline2\nline3\n";
    for (int i = 0; msgs[i]; i++)
        uart_buf_isr_put(&ub, (uint8_t)msgs[i]);

    char line[64];
    assert(uart_buf_read_line(&ub, line, sizeof(line)) == 5);
    assert(strcmp(line, "line1") == 0);
    assert(uart_buf_read_line(&ub, line, sizeof(line)) == 5);
    assert(strcmp(line, "line2") == 0);
    assert(uart_buf_read_line(&ub, line, sizeof(line)) == 5);
    assert(strcmp(line, "line3") == 0);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== UART Ring Buffer Tests ===\n\n");

    test_basic();
    test_full();
    test_read_line();
    test_multiple_lines();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
