/**
 * Bit Manipulation - Implement all functions declared in bit_ops.h
 *
 * TODO: Fill in each function body. Compile and run the test to verify.
 *
 * Compile: gcc -Wall -Wextra -o test_bit_ops bit_ops.c test_bit_ops.c
 */
#include "bit_ops.h"

/* ---- Basic Bit Operations ---- */

void bit_set(uint32_t *val, int n)
{
    /* TODO: Set the nth bit */
    (void)val; (void)n;
}

void bit_clear(uint32_t *val, int n)
{
    /* TODO: Clear the nth bit */
    (void)val; (void)n;
}

void bit_toggle(uint32_t *val, int n)
{
    /* TODO: Toggle the nth bit */
    (void)val; (void)n;
}

int bit_check(uint32_t val, int n)
{
    /* TODO: Return 1 if nth bit is set, 0 otherwise */
    (void)val; (void)n;
    return 0;
}

/* ---- Classic Interview Problems ---- */

int count_set_bits(uint32_t n)
{
    /*
     * TODO: Count number of 1-bits (Hamming weight)
     * Hint: Brian Kernighan's algorithm - n & (n-1) clears lowest set bit
     */
    (void)n;
    return 0;
}

uint32_t reverse_bits(uint32_t n)
{
    /*
     * TODO: Reverse all 32 bits
     * e.g., 0b1010...0000 -> 0b0000...0101
     */
    (void)n;
    return 0;
}

int is_power_of_two(uint32_t n)
{
    /*
     * TODO: Return 1 if n is a power of 2, 0 otherwise
     * Hint: A power of 2 has exactly one bit set
     */
    (void)n;
    return 0;
}

int find_single_number(int *nums, int size)
{
    /*
     * TODO: Every element appears twice except one. Find it.
     * Hint: XOR all elements
     */
    (void)nums; (void)size;
    return 0;
}

void swap_without_temp(int *a, int *b)
{
    /*
     * TODO: Swap *a and *b using XOR (no temporary variable)
     * Be careful about the case where a == b (same pointer)
     */
    (void)a; (void)b;
}

uint32_t extract_bits(uint32_t val, int p, int k)
{
    /*
     * TODO: Extract k bits starting at position p
     * Example: extract_bits(0xFF, 4, 4) should return 0x0F
     */
    (void)val; (void)p; (void)k;
    return 0;
}

uint32_t set_bit_range(uint32_t val, int low, int high)
{
    /*
     * TODO: Set all bits from position low to high (inclusive)
     */
    (void)val; (void)low; (void)high;
    return 0;
}
