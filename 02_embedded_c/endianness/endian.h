/**
 * Endianness - Essential Embedded Knowledge
 *
 * Interview questions:
 * - "What is endianness? Explain big-endian vs little-endian."
 * - "How do you determine the endianness of the system at runtime?"
 * - "Convert this value from network byte order to host byte order."
 * - "Parse this binary protocol that uses big-endian encoding."
 */
#ifndef ENDIAN_H
#define ENDIAN_H

#include <stdint.h>
#include <stddef.h>

/* Detect system endianness at runtime. Return 1 if little-endian, 0 if big-endian. */
int is_little_endian(void);

/* Byte-swap functions */
uint16_t swap16(uint16_t val);
uint32_t swap32(uint32_t val);

/* Convert between host and network (big-endian) byte order */
uint16_t host_to_network16(uint16_t val);
uint16_t network_to_host16(uint16_t val);
uint32_t host_to_network32(uint32_t val);
uint32_t network_to_host32(uint32_t val);

/*
 * Read a big-endian uint32 from a byte buffer.
 * This must work regardless of host endianness and alignment.
 * buf points to 4 bytes in big-endian order.
 */
uint32_t read_be32(const uint8_t *buf);

/* Write a uint32 to a byte buffer in big-endian order. */
void write_be32(uint8_t *buf, uint32_t val);

/* Read a little-endian uint16 from a byte buffer. */
uint16_t read_le16(const uint8_t *buf);

/* Write a uint16 to a byte buffer in little-endian order. */
void write_le16(uint8_t *buf, uint16_t val);

/*
 * Bonus: Parse a simple network packet header (all fields big-endian):
 *
 * Offset  Size  Field
 * 0       2     packet_type
 * 2       2     payload_length
 * 4       4     sequence_number
 * 8       N     payload (payload_length bytes)
 */
typedef struct {
    uint16_t packet_type;
    uint16_t payload_length;
    uint32_t sequence_number;
} packet_header_t;

/* Parse header from raw bytes (big-endian wire format) */
int parse_packet_header(const uint8_t *raw, size_t raw_len, packet_header_t *hdr);

/* Serialize header to raw bytes (big-endian wire format) */
void serialize_packet_header(uint8_t *raw, const packet_header_t *hdr);

#endif /* ENDIAN_H */
