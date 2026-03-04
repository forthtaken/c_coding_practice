/**
 * Test suite for endianness exercises.
 * Compile: gcc -Wall -Wextra -o test_endian endian.c test_endian.c
 */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "endian.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_detect_endian(void)
{
    TEST("is_little_endian");
    int result = is_little_endian();
    /* x86/ARM are little-endian */
    printf("(system is %s-endian) ", result ? "little" : "big");
    assert(result == 0 || result == 1);
    PASS(); tests_passed++; tests_total++;
}

static void test_swap16(void)
{
    TEST("swap16");
    assert(swap16(0x1234) == 0x3412);
    assert(swap16(0xFF00) == 0x00FF);
    assert(swap16(0x0000) == 0x0000);
    PASS(); tests_passed++; tests_total++;
}

static void test_swap32(void)
{
    TEST("swap32");
    assert(swap32(0x12345678) == 0x78563412);
    assert(swap32(0xFF000000) == 0x000000FF);
    PASS(); tests_passed++; tests_total++;
}

static void test_read_be32(void)
{
    TEST("read_be32");
    uint8_t buf[] = {0x12, 0x34, 0x56, 0x78};
    assert(read_be32(buf) == 0x12345678);
    uint8_t buf2[] = {0x00, 0x00, 0x00, 0x01};
    assert(read_be32(buf2) == 1);
    PASS(); tests_passed++; tests_total++;
}

static void test_write_be32(void)
{
    TEST("write_be32");
    uint8_t buf[4];
    write_be32(buf, 0xDEADBEEF);
    assert(buf[0] == 0xDE);
    assert(buf[1] == 0xAD);
    assert(buf[2] == 0xBE);
    assert(buf[3] == 0xEF);
    PASS(); tests_passed++; tests_total++;
}

static void test_read_le16(void)
{
    TEST("read_le16");
    uint8_t buf[] = {0x34, 0x12};
    assert(read_le16(buf) == 0x1234);
    PASS(); tests_passed++; tests_total++;
}

static void test_write_le16(void)
{
    TEST("write_le16");
    uint8_t buf[2];
    write_le16(buf, 0xABCD);
    assert(buf[0] == 0xCD);
    assert(buf[1] == 0xAB);
    PASS(); tests_passed++; tests_total++;
}

static void test_parse_packet_header(void)
{
    TEST("parse_packet_header");
    /* Big-endian encoded: type=0x0001, len=0x000A, seq=0x00000042 */
    uint8_t raw[] = {0x00, 0x01, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x42};
    packet_header_t hdr;
    assert(parse_packet_header(raw, sizeof(raw), &hdr) == 0);
    assert(hdr.packet_type == 1);
    assert(hdr.payload_length == 10);
    assert(hdr.sequence_number == 0x42);

    /* Too short */
    assert(parse_packet_header(raw, 4, &hdr) == -1);
    PASS(); tests_passed++; tests_total++;
}

static void test_serialize_packet_header(void)
{
    TEST("serialize_packet_header");
    packet_header_t hdr = {.packet_type = 0x0100, .payload_length = 64, .sequence_number = 0xCAFE};
    uint8_t raw[8];
    serialize_packet_header(raw, &hdr);

    packet_header_t hdr2;
    parse_packet_header(raw, 8, &hdr2);
    assert(hdr2.packet_type == hdr.packet_type);
    assert(hdr2.payload_length == hdr.payload_length);
    assert(hdr2.sequence_number == hdr.sequence_number);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Endianness Tests ===\n\n");

    test_detect_endian();
    test_swap16();
    test_swap32();
    test_read_be32();
    test_write_be32();
    test_read_le16();
    test_write_le16();
    test_parse_packet_header();
    test_serialize_packet_header();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
