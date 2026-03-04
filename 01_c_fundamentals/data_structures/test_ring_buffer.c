/**
 * Test suite for ring buffer.
 * Compile: gcc -Wall -Wextra -o test_ringbuf ring_buffer.c test_ring_buffer.c
 */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "ring_buffer.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

#define BUF_SIZE 16
static uint8_t buffer[BUF_SIZE];

static void test_init(void)
{
    TEST("ring_init");
    ring_buf_t rb;
    assert(ring_init(&rb, buffer, BUF_SIZE) == 0);
    assert(ring_is_empty(&rb) == 1);
    assert(ring_is_full(&rb) == 0);
    assert(ring_count(&rb) == 0);
    assert(ring_free_space(&rb) == BUF_SIZE);

    /* Non-power-of-2 should fail */
    assert(ring_init(&rb, buffer, 5) == -1);
    PASS(); tests_passed++; tests_total++;
}

static void test_put_get(void)
{
    TEST("put_get");
    ring_buf_t rb;
    ring_init(&rb, buffer, BUF_SIZE);

    assert(ring_put(&rb, 0xAA) == 0);
    assert(ring_put(&rb, 0xBB) == 0);
    assert(ring_count(&rb) == 2);

    uint8_t byte;
    assert(ring_get(&rb, &byte) == 0);
    assert(byte == 0xAA);
    assert(ring_get(&rb, &byte) == 0);
    assert(byte == 0xBB);
    assert(ring_is_empty(&rb) == 1);

    /* Get from empty should fail */
    assert(ring_get(&rb, &byte) == -1);
    PASS(); tests_passed++; tests_total++;
}

static void test_full(void)
{
    TEST("full_buffer");
    ring_buf_t rb;
    ring_init(&rb, buffer, BUF_SIZE);

    for (int i = 0; i < BUF_SIZE; i++) {
        assert(ring_put(&rb, (uint8_t)i) == 0);
    }
    assert(ring_is_full(&rb) == 1);
    assert(ring_put(&rb, 0xFF) == -1); /* Should fail */
    PASS(); tests_passed++; tests_total++;
}

static void test_wrap_around(void)
{
    TEST("wrap_around");
    ring_buf_t rb;
    ring_init(&rb, buffer, BUF_SIZE);

    /* Fill half, drain, fill again - forces wrap */
    for (int i = 0; i < BUF_SIZE / 2; i++)
        ring_put(&rb, (uint8_t)i);
    uint8_t byte;
    for (int i = 0; i < BUF_SIZE / 2; i++)
        ring_get(&rb, &byte);

    /* Now fill completely - this wraps around */
    for (int i = 0; i < BUF_SIZE; i++)
        assert(ring_put(&rb, (uint8_t)(i + 100)) == 0);

    for (int i = 0; i < BUF_SIZE; i++) {
        assert(ring_get(&rb, &byte) == 0);
        assert(byte == (uint8_t)(i + 100));
    }
    PASS(); tests_passed++; tests_total++;
}

static void test_peek(void)
{
    TEST("peek");
    ring_buf_t rb;
    ring_init(&rb, buffer, BUF_SIZE);

    ring_put(&rb, 0x42);
    uint8_t byte;
    assert(ring_peek(&rb, &byte) == 0);
    assert(byte == 0x42);
    assert(ring_count(&rb) == 1); /* Peek shouldn't consume */
    PASS(); tests_passed++; tests_total++;
}

static void test_bulk_write_read(void)
{
    TEST("bulk_write_read");
    ring_buf_t rb;
    ring_init(&rb, buffer, BUF_SIZE);

    uint8_t data[] = "Hello, Ring!"; /* 12 bytes */
    size_t written = ring_write(&rb, data, sizeof(data) - 1);
    assert(written == 12);
    assert(ring_count(&rb) == 12);

    uint8_t out[16] = {0};
    size_t read = ring_read(&rb, out, 12);
    assert(read == 12);
    assert(memcmp(out, "Hello, Ring!", 12) == 0);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Ring Buffer Tests ===\n\n");

    test_init();
    test_put_get();
    test_full();
    test_wrap_around();
    test_peek();
    test_bulk_write_read();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
