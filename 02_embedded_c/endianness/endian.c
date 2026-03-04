/**
 * Endianness - Implementation
 *
 * TODO: Implement all functions.
 *
 * Compile: gcc -Wall -Wextra -o test_endian endian.c test_endian.c
 */
#include "endian.h"
#include <stddef.h>

int is_little_endian(void)
{
    /*
     * TODO: Classic trick - store a multi-byte value and check the first byte.
     * uint16_t val = 1;
     * If *((uint8_t*)&val) == 1, it's little-endian.
     */
    return 0;
}

uint16_t swap16(uint16_t val)
{
    /* TODO: Swap bytes of a 16-bit value */
    (void)val;
    return 0;
}

uint32_t swap32(uint32_t val)
{
    /* TODO: Swap bytes of a 32-bit value */
    (void)val;
    return 0;
}

uint16_t host_to_network16(uint16_t val)
{
    /* TODO: If host is little-endian, swap; otherwise return as-is */
    (void)val;
    return 0;
}

uint16_t network_to_host16(uint16_t val)
{
    /* Same as host_to_network16 (symmetric operation) */
    return host_to_network16(val);
}

uint32_t host_to_network32(uint32_t val)
{
    (void)val;
    return 0;
}

uint32_t network_to_host32(uint32_t val)
{
    return host_to_network32(val);
}

uint32_t read_be32(const uint8_t *buf)
{
    /*
     * TODO: Read 4 bytes as big-endian uint32.
     * Shift and OR each byte into position.
     * This approach is portable (works on any endianness, any alignment).
     */
    (void)buf;
    return 0;
}

void write_be32(uint8_t *buf, uint32_t val)
{
    /* TODO: Write uint32 as 4 bytes in big-endian order */
    (void)buf; (void)val;
}

uint16_t read_le16(const uint8_t *buf)
{
    /* TODO */
    (void)buf;
    return 0;
}

void write_le16(uint8_t *buf, uint16_t val)
{
    /* TODO */
    (void)buf; (void)val;
}

int parse_packet_header(const uint8_t *raw, size_t raw_len, packet_header_t *hdr)
{
    /*
     * TODO: Parse the 8-byte header from raw bytes.
     * Return 0 on success, -1 if raw_len < 8.
     */
    (void)raw; (void)raw_len; (void)hdr;
    return -1;
}

void serialize_packet_header(uint8_t *raw, const packet_header_t *hdr)
{
    /* TODO: Serialize header to 8 bytes in big-endian wire format */
    (void)raw; (void)hdr;
}
