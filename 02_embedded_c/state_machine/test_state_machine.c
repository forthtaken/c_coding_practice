/**
 * Test suite for state machine parser.
 * Compile: gcc -Wall -Wextra -o test_sm state_machine.c test_state_machine.c
 */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "state_machine.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_valid_frame(void)
{
    TEST("valid_frame");
    frame_parser_t p;
    parser_init(&p);

    uint8_t payload[] = {0x01, 0x02, 0x03};
    uint8_t frame[256];
    size_t len = frame_build(frame, payload, 3);
    assert(len == 6); /* start + length + 3 payload + checksum */

    parse_result_t result = PARSE_IN_PROGRESS;
    for (size_t i = 0; i < len; i++) {
        result = parser_feed(&p, frame[i]);
        if (i < len - 1)
            assert(result == PARSE_IN_PROGRESS);
    }
    assert(result == PARSE_COMPLETE);
    assert(p.received_len == 3);
    assert(memcmp(p.payload, payload, 3) == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_bad_checksum(void)
{
    TEST("bad_checksum");
    frame_parser_t p;
    parser_init(&p);

    uint8_t frame[] = {0xAA, 0x02, 0x10, 0x20, 0xFF}; /* Wrong checksum */
    parse_result_t result = PARSE_IN_PROGRESS;
    for (int i = 0; i < 5; i++)
        result = parser_feed(&p, frame[i]);
    assert(result == PARSE_ERROR);
    PASS(); tests_passed++; tests_total++;
}

static void test_garbage_before_start(void)
{
    TEST("garbage_before_start");
    frame_parser_t p;
    parser_init(&p);

    /* Feed garbage, then a valid frame */
    uint8_t garbage[] = {0x00, 0xFF, 0x12, 0x34};
    for (int i = 0; i < 4; i++)
        assert(parser_feed(&p, garbage[i]) == PARSE_IN_PROGRESS);

    uint8_t payload[] = {0x42};
    uint8_t frame[256];
    size_t len = frame_build(frame, payload, 1);

    parse_result_t result = PARSE_IN_PROGRESS;
    for (size_t i = 0; i < len; i++)
        result = parser_feed(&p, frame[i]);
    assert(result == PARSE_COMPLETE);
    assert(p.payload[0] == 0x42);
    PASS(); tests_passed++; tests_total++;
}

static void test_back_to_back_frames(void)
{
    TEST("back_to_back_frames");
    frame_parser_t p;
    parser_init(&p);

    uint8_t p1[] = {0x0A};
    uint8_t p2[] = {0x0B, 0x0C};
    uint8_t f1[256], f2[256];
    size_t l1 = frame_build(f1, p1, 1);
    size_t l2 = frame_build(f2, p2, 2);

    /* Parse first frame */
    parse_result_t result;
    for (size_t i = 0; i < l1; i++)
        result = parser_feed(&p, f1[i]);
    assert(result == PARSE_COMPLETE);

    /* Parse second frame immediately */
    parser_init(&p);
    for (size_t i = 0; i < l2; i++)
        result = parser_feed(&p, f2[i]);
    assert(result == PARSE_COMPLETE);
    assert(p.received_len == 2);
    PASS(); tests_passed++; tests_total++;
}

static void test_zero_length(void)
{
    TEST("zero_length_error");
    frame_parser_t p;
    parser_init(&p);

    assert(parser_feed(&p, 0xAA) == PARSE_IN_PROGRESS);
    parse_result_t result = parser_feed(&p, 0x00); /* Zero length */
    assert(result == PARSE_ERROR);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== State Machine Parser Tests ===\n\n");

    test_valid_frame();
    test_bad_checksum();
    test_garbage_before_start();
    test_back_to_back_frames();
    test_zero_length();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
