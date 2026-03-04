/**
 * Test suite for bit manipulation exercises.
 * Compile: gcc -Wall -Wextra -o test_bit_ops bit_ops.c test_bit_ops.c
 */
#include <stdio.h>
#include <assert.h>
#include "bit_ops.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_bit_set(void)
{
    TEST("bit_set");
    uint32_t v = 0;
    bit_set(&v, 0);
    assert(v == 1);
    bit_set(&v, 3);
    assert(v == 9);
    bit_set(&v, 31);
    assert(v == 0x80000009);
    PASS(); tests_passed++; tests_total++;
}

static void test_bit_clear(void)
{
    TEST("bit_clear");
    uint32_t v = 0xFF;
    bit_clear(&v, 0);
    assert(v == 0xFE);
    bit_clear(&v, 7);
    assert(v == 0x7E);
    PASS(); tests_passed++; tests_total++;
}

static void test_bit_toggle(void)
{
    TEST("bit_toggle");
    uint32_t v = 0;
    bit_toggle(&v, 5);
    assert(v == 32);
    bit_toggle(&v, 5);
    assert(v == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_bit_check(void)
{
    TEST("bit_check");
    assert(bit_check(0x80, 7) == 1);
    assert(bit_check(0x80, 6) == 0);
    assert(bit_check(1, 0) == 1);
    PASS(); tests_passed++; tests_total++;
}

static void test_count_set_bits(void)
{
    TEST("count_set_bits");
    assert(count_set_bits(0) == 0);
    assert(count_set_bits(1) == 1);
    assert(count_set_bits(0xFF) == 8);
    assert(count_set_bits(0xFFFFFFFF) == 32);
    assert(count_set_bits(0xAAAAAAAA) == 16);
    PASS(); tests_passed++; tests_total++;
}

static void test_reverse_bits(void)
{
    TEST("reverse_bits");
    assert(reverse_bits(1) == 0x80000000);
    assert(reverse_bits(0x80000000) == 1);
    assert(reverse_bits(0xFFFFFFFF) == 0xFFFFFFFF);
    assert(reverse_bits(0) == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_is_power_of_two(void)
{
    TEST("is_power_of_two");
    assert(is_power_of_two(1) == 1);
    assert(is_power_of_two(2) == 1);
    assert(is_power_of_two(1024) == 1);
    assert(is_power_of_two(3) == 0);
    assert(is_power_of_two(0) == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_find_single_number(void)
{
    TEST("find_single_number");
    int a1[] = {2, 2, 1};
    assert(find_single_number(a1, 3) == 1);
    int a2[] = {4, 1, 2, 1, 2};
    assert(find_single_number(a2, 5) == 4);
    int a3[] = {42};
    assert(find_single_number(a3, 1) == 42);
    PASS(); tests_passed++; tests_total++;
}

static void test_swap_without_temp(void)
{
    TEST("swap_without_temp");
    int a = 5, b = 10;
    swap_without_temp(&a, &b);
    assert(a == 10 && b == 5);
    a = -1; b = 100;
    swap_without_temp(&a, &b);
    assert(a == 100 && b == -1);
    PASS(); tests_passed++; tests_total++;
}

static void test_extract_bits(void)
{
    TEST("extract_bits");
    assert(extract_bits(0xFF, 4, 4) == 0x0F);
    assert(extract_bits(0xABCD, 8, 8) == 0xAB);
    assert(extract_bits(0x1, 0, 1) == 1);
    PASS(); tests_passed++; tests_total++;
}

static void test_set_bit_range(void)
{
    TEST("set_bit_range");
    assert(set_bit_range(0, 0, 3) == 0x0F);
    assert(set_bit_range(0, 4, 7) == 0xF0);
    assert(set_bit_range(0, 0, 31) == 0xFFFFFFFF);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Bit Manipulation Tests ===\n\n");

    test_bit_set();
    test_bit_clear();
    test_bit_toggle();
    test_bit_check();
    test_count_set_bits();
    test_reverse_bits();
    test_is_power_of_two();
    test_find_single_number();
    test_swap_without_temp();
    test_extract_bits();
    test_set_bit_range();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
