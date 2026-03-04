/**
 * State Machine - Common Firmware Interview Pattern
 *
 * Implement a table-driven state machine for a simple protocol parser.
 *
 * Scenario: Parse incoming bytes for a frame format:
 *   [START_BYTE] [LENGTH] [PAYLOAD...] [CHECKSUM]
 *
 * START_BYTE = 0xAA
 * LENGTH = number of payload bytes (1-255)
 * CHECKSUM = XOR of all payload bytes
 *
 * This pattern is used in UART protocols, sensor interfaces, etc.
 */
#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <stdint.h>
#include <stddef.h>

#define FRAME_START_BYTE  0xAA
#define FRAME_MAX_PAYLOAD 255

typedef enum {
    STATE_IDLE,         /* Waiting for start byte */
    STATE_LENGTH,       /* Waiting for length byte */
    STATE_PAYLOAD,      /* Receiving payload bytes */
    STATE_CHECKSUM,     /* Waiting for checksum byte */
    STATE_COUNT
} parser_state_t;

typedef enum {
    PARSE_IN_PROGRESS,  /* Still parsing, feed more bytes */
    PARSE_COMPLETE,     /* Valid frame received */
    PARSE_ERROR,        /* Checksum mismatch or other error */
} parse_result_t;

typedef struct {
    parser_state_t state;
    uint8_t  payload[FRAME_MAX_PAYLOAD];
    uint8_t  expected_len;
    uint8_t  received_len;
    uint8_t  checksum;
} frame_parser_t;

/* Initialize / reset the parser */
void parser_init(frame_parser_t *p);

/*
 * Feed one byte to the parser.
 * Returns:
 *   PARSE_IN_PROGRESS - keep feeding bytes
 *   PARSE_COMPLETE    - frame complete, payload is in p->payload[0..p->received_len-1]
 *   PARSE_ERROR       - checksum error, parser is reset
 */
parse_result_t parser_feed(frame_parser_t *p, uint8_t byte);

/*
 * Helper: Build a valid frame into buf.
 * Returns total frame length (1 + 1 + payload_len + 1).
 * buf must be large enough.
 */
size_t frame_build(uint8_t *buf, const uint8_t *payload, uint8_t payload_len);

#endif /* STATE_MACHINE_H */
