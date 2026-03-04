/**
 * State Machine - Implementation
 *
 * TODO: Implement the parser and frame builder.
 *
 * Compile: gcc -Wall -Wextra -o test_sm state_machine.c test_state_machine.c
 */
#include "state_machine.h"
#include <string.h>

void parser_init(frame_parser_t *p)
{
    /* TODO: Reset all fields to initial state */
    (void)p;
}

parse_result_t parser_feed(frame_parser_t *p, uint8_t byte)
{
    /*
     * TODO: Implement the state machine.
     *
     * STATE_IDLE:
     *   - If byte == FRAME_START_BYTE, transition to STATE_LENGTH
     *   - Otherwise, stay in IDLE
     *
     * STATE_LENGTH:
     *   - Store expected_len = byte
     *   - If expected_len == 0, that's an error -> reset to IDLE
     *   - Otherwise, reset checksum and received_len, go to STATE_PAYLOAD
     *
     * STATE_PAYLOAD:
     *   - Store byte in payload[received_len++]
     *   - XOR byte into running checksum
     *   - If received_len == expected_len, go to STATE_CHECKSUM
     *
     * STATE_CHECKSUM:
     *   - If byte == checksum, return PARSE_COMPLETE
     *   - Otherwise, reset and return PARSE_ERROR
     *   - Either way, go back to STATE_IDLE
     */
    (void)p; (void)byte;
    return PARSE_IN_PROGRESS;
}

size_t frame_build(uint8_t *buf, const uint8_t *payload, uint8_t payload_len)
{
    /*
     * TODO: Build frame: [0xAA] [len] [payload...] [xor checksum]
     * Return total frame size.
     */
    (void)buf; (void)payload; (void)payload_len;
    return 0;
}
