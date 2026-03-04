/**
 * Test suite for struct alignment exercises.
 * Compile: gcc -Wall -Wextra -o test_struct struct_alignment.c test_struct_alignment.c
 */
#include <stdio.h>
#include <assert.h>
#include <stddef.h>
#include "struct_alignment.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_sizeof_structs(void)
{
    TEST("sizeof structs");
    printf("\n");

    /* Print actual sizes - compare with your predictions */
    printf("    sizeof(struct A) = %zu  (char, int, char)\n", sizeof(struct A));
    printf("    sizeof(struct B) = %zu  (char, char, int)\n", sizeof(struct B));
    printf("    sizeof(struct C) = %zu  (char, double, int)\n", sizeof(struct C));
    printf("    sizeof(struct D) = %zu  (char, int, double)\n", sizeof(struct D));
    printf("    sizeof(struct E) = %zu  (packed: char, int, char)\n", sizeof(struct E));
    printf("    sizeof(struct C_optimized) = %zu\n", sizeof(struct C_optimized));

    /* Verify expected values (64-bit system) */
    assert(sizeof(struct A) == 12);  /* 1 + 3pad + 4 + 1 + 3pad = 12 */
    assert(sizeof(struct B) == 8);   /* 1 + 1 + 2pad + 4 = 8 */
    assert(sizeof(struct C) == 24);  /* 1 + 7pad + 8 + 4 + 4pad = 24 */
    assert(sizeof(struct D) == 16);  /* 1 + 3pad + 4 + 8 = 16 */
    assert(sizeof(struct E) == 6);   /* packed: 1 + 4 + 1 = 6 */

    /* Optimized C should be <= struct D (16 bytes) */
    assert(sizeof(struct C_optimized) <= sizeof(struct C));

    printf("  %-30s", "");
    PASS(); tests_passed++; tests_total++;
}

static void test_offsetof_macro(void)
{
    TEST("offsetof / MY_OFFSETOF");
    /* Verify standard offsetof works */
    assert(offsetof(struct A, c) == 0);
    assert(offsetof(struct A, i) == 4);
    assert(offsetof(struct A, d) == 8);

    printf("\n");
    printf("    offsetof(example_device, id)     = %zu\n", offsetof(struct example_device, id));
    printf("    offsetof(example_device, name)    = %zu\n", offsetof(struct example_device, name));
    printf("    offsetof(example_device, status)  = %zu\n", offsetof(struct example_device, status));
    printf("    offsetof(example_device, private) = %zu\n", offsetof(struct example_device, private_data));

    printf("  %-30s", "");
    PASS(); tests_passed++; tests_total++;
}

static void test_container_of_pattern(void)
{
    TEST("container_of pattern");
    struct example_device dev = {
        .id = 42,
        .name = "sensor0",
        .status = 1,
        .private_data = NULL
    };

    size_t offset = get_status_offset();
    assert(offset == offsetof(struct example_device, status));

    struct example_device *recovered = device_from_status(&dev.status);
    assert(recovered == &dev);
    assert(recovered->id == 42);
    PASS(); tests_passed++; tests_total++;
}

static void test_bitfields(void)
{
    TEST("bit fields");
    struct gpio_reg reg = {0};
    assert(sizeof(reg) == 4); /* Should be 32 bits total */

    reg.pin0_mode = 1;  /* Input mode */
    reg.pin1_mode = 2;  /* Output mode */
    reg.pin2_mode = 3;  /* Alternate function */
    reg.pin3_mode = 0;  /* Analog mode */

    assert(reg.pin0_mode == 1);
    assert(reg.pin1_mode == 2);
    assert(reg.pin2_mode == 3);
    assert(reg.pin3_mode == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_const_volatile(void)
{
    TEST("const/volatile semantics");

    /* const int * -- pointer to const int (can't modify *p) */
    int x = 10;
    const int *p1 = &x;
    /* *p1 = 20; // ERROR: can't modify through const int* */
    p1 = &x;  /* OK: can change what p1 points to */

    /* int *const -- const pointer to int (can't modify p) */
    int *const p2 = &x;
    *p2 = 20;  /* OK: can modify the value */
    /* p2 = &x; // ERROR: can't change what p2 points to */

    /* volatile: tells compiler the value can change unexpectedly */
    volatile int v = 0;
    v = 1;
    /* Compiler must re-read v every time, can't optimize away */
    assert(v == 1);

    assert(x == 20);
    (void)p1;
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Struct Alignment & Keywords Tests ===\n\n");

    test_sizeof_structs();
    test_offsetof_macro();
    test_container_of_pattern();
    test_bitfields();
    test_const_volatile();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
