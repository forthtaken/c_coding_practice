/**
 * Bit Manipulation - Common Interview Problems
 *
 * Practice these fundamental bit operations. They appear in nearly
 * every embedded/firmware C interview.
 */
#ifndef BIT_OPS_H
#define BIT_OPS_H

#include <stdint.h>

/* ---- Basic Bit Operations ---- */

/* Set the nth bit of *val */
void bit_set(uint32_t *val, int n);

/* Clear the nth bit of *val */
void bit_clear(uint32_t *val, int n);

/* Toggle the nth bit of *val */
void bit_toggle(uint32_t *val, int n);

/* Check if nth bit is set. Return 1 if set, 0 if not */
int bit_check(uint32_t val, int n);

/* ---- Classic Interview Problems ---- */

/* Count the number of set bits (Hamming weight) */
int count_set_bits(uint32_t n);

/* Reverse all bits in a 32-bit integer */
uint32_t reverse_bits(uint32_t n);

/* Check if n is a power of 2 */
int is_power_of_two(uint32_t n);

/* Find the only number that appears once (all others appear twice) */
int find_single_number(int *nums, int size);

/* Swap two integers without a temporary variable */
void swap_without_temp(int *a, int *b);

/* Extract bits from position p to p+k-1 (k bits starting at position p) */
uint32_t extract_bits(uint32_t val, int p, int k);

/* Set a range of bits [low..high] in val */
uint32_t set_bit_range(uint32_t val, int low, int high);

#endif /* BIT_OPS_H */
