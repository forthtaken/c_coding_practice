/**
 * Test suite for preprocessor exercises.
 * Compile: gcc -Wall -Wextra -DDEBUG -o test_preproc preprocessor.c test_preprocessor.c
 */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "preprocessor.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_max_min(void)
{
    TEST("MAX/MIN macros");
    assert(MAX_SIMPLE(3, 5) == 5);
    assert(MAX_SIMPLE(-1, -5) == -1);
    assert(MIN_SIMPLE(3, 5) == 3);
    assert(MIN_SIMPLE(-1, -5) == -5);
    assert(CLAMP(10, 0, 5) == 5);
    assert(CLAMP(-1, 0, 5) == 0);
    assert(CLAMP(3, 0, 5) == 3);
    PASS(); tests_passed++; tests_total++;
}

static void test_max_safe(void)
{
    TEST("MAX_SAFE (no double eval)");
    int x = 3;
    int result = MAX_SAFE(x++, 2);
    /* With safe macro, x should only be incremented once */
    assert(result == 3);
    assert(x == 4);  /* x++ happened exactly once */
    PASS(); tests_passed++; tests_total++;
}

static void test_array_size(void)
{
    TEST("ARRAY_SIZE");
    int arr[10];
    assert(ARRAY_SIZE(arr) == 10);
    char str[] = "hello";
    assert(ARRAY_SIZE(str) == 6); /* includes null terminator */
    uint32_t buf[256];
    assert(ARRAY_SIZE(buf) == 256);
    PASS(); tests_passed++; tests_total++;
}

static void test_container_of(void)
{
    TEST("container_of");
    struct test_struct {
        int a;
        char b;
        int c;
    };
    struct test_struct s = {10, 'x', 30};
    int *pc = &s.c;
    struct test_struct *ps = container_of(pc, struct test_struct, c);
    assert(ps == &s);
    assert(ps->a == 10);
    assert(ps->b == 'x');
    PASS(); tests_passed++; tests_total++;
}

static void test_bit_macros(void)
{
    TEST("BIT/BITS_MASK/GET/SET_FIELD");
    assert(BIT(0) == 1);
    assert(BIT(3) == 8);
    assert(BIT(31) == 0x80000000);

    /* BITS_MASK(7, 4) should be 0xF0 */
    assert(BITS_MASK(7, 4) == 0xF0);
    assert(BITS_MASK(3, 0) == 0x0F);
    assert(BITS_MASK(15, 0) == 0xFFFF);

    /* GET_FIELD */
    assert(GET_FIELD(0xABCD, 15, 8) == 0xAB);
    assert(GET_FIELD(0xABCD, 7, 0) == 0xCD);

    /* SET_FIELD */
    uint32_t val = 0;
    val = SET_FIELD(val, 7, 4, 0xA);
    assert(val == 0xA0);
    val = SET_FIELD(val, 3, 0, 0x5);
    assert(val == 0xA5);
    PASS(); tests_passed++; tests_total++;
}

static void test_set_and_count(void)
{
    TEST("SET_AND_COUNT (do-while)");
    macro_counter = 0;
    int x = 0;
    SET_AND_COUNT(&x, 42);
    assert(x == 42);
    assert(macro_counter == 1);
    SET_AND_COUNT(&x, 99);
    assert(x == 99);
    assert(macro_counter == 2);

    /* Test in if-else context (this is why do-while(0) matters) */
    if (1)
        SET_AND_COUNT(&x, 100);
    else
        SET_AND_COUNT(&x, 200);
    assert(x == 100);
    assert(macro_counter == 3);
    PASS(); tests_passed++; tests_total++;
}

static void test_stringify(void)
{
    TEST("STRINGIFY/XSTRINGIFY");
    assert(strcmp(STRINGIFY(hello), "hello") == 0);
    #define MY_VAL 42
    /* STRINGIFY(MY_VAL) gives "MY_VAL", XSTRINGIFY(MY_VAL) gives "42" */
    assert(strcmp(STRINGIFY(MY_VAL), "MY_VAL") == 0);
    assert(strcmp(XSTRINGIFY(MY_VAL), "42") == 0);
    #undef MY_VAL
    PASS(); tests_passed++; tests_total++;
}

static void test_error_xmacro(void)
{
    TEST("X-macro error_to_string");
    assert(strcmp(error_to_string(ERR_NONE), "No error") == 0);
    assert(strcmp(error_to_string(ERR_TIMEOUT), "Timeout") == 0);
    assert(strcmp(error_to_string(ERR_OVERFLOW), "Buffer overflow") == 0);
    assert(strcmp(error_to_string(ERR_INVALID), "Invalid input") == 0);
    assert(strcmp(error_to_string(ERR_HARDWARE), "Hardware fault") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_error_from_string(void)
{
    TEST("X-macro error_from_string");
    assert(error_from_string("ERR_NONE") == 0);
    assert(error_from_string("ERR_TIMEOUT") == 1);
    assert(error_from_string("ERR_HARDWARE") == 4);
    assert(error_from_string("ERR_BOGUS") == -1);
    PASS(); tests_passed++; tests_total++;
}

static void test_swap_macro(void)
{
    TEST("SWAP macro");
    int a = 10, b = 20;
    SWAP(a, b);
    assert(a == 20 && b == 10);

    float fa = 1.5f, fb = 2.5f;
    SWAP(fa, fb);
    assert(fa == 2.5f && fb == 1.5f);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Preprocessor Tests ===\n\n");

    test_max_min();
    test_max_safe();
    test_array_size();
    test_container_of();
    test_bit_macros();
    test_set_and_count();
    test_stringify();
    test_error_xmacro();
    test_error_from_string();
    test_swap_macro();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
