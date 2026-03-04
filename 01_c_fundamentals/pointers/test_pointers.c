/**
 * Test suite for pointer exercises.
 * Compile: gcc -Wall -Wextra -o test_pointers pointers.c test_pointers.c
 */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "pointers.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_ptr_swap(void)
{
    TEST("ptr_swap");
    int a = 42, b = 99;
    ptr_swap(&a, &b);
    assert(a == 99 && b == 42);
    PASS(); tests_passed++; tests_total++;
}

static void test_array_reverse(void)
{
    TEST("array_reverse");
    int arr[] = {1, 2, 3, 4, 5};
    array_reverse(arr, 5);
    assert(arr[0] == 5 && arr[1] == 4 && arr[2] == 3 && arr[3] == 2 && arr[4] == 1);

    int arr2[] = {1, 2, 3, 4};
    array_reverse(arr2, 4);
    assert(arr2[0] == 4 && arr2[1] == 3 && arr2[2] == 2 && arr2[3] == 1);
    PASS(); tests_passed++; tests_total++;
}

static void test_array_max(void)
{
    TEST("array_max");
    int arr[] = {3, 7, 1, 9, 4};
    int *p = array_max(arr, 5);
    assert(p == &arr[3]);
    assert(*p == 9);
    PASS(); tests_passed++; tests_total++;
}

static int double_it(int x) { return x * 2; }

static void test_array_map(void)
{
    TEST("array_map");
    int arr[] = {1, 2, 3};
    array_map(arr, 3, double_it);
    assert(arr[0] == 2 && arr[1] == 4 && arr[2] == 6);
    PASS(); tests_passed++; tests_total++;
}

static int cmp_asc(int a, int b) { return a - b; }
static int cmp_desc(int a, int b) { return b - a; }

static void test_array_sort(void)
{
    TEST("array_sort");
    int arr[] = {5, 3, 1, 4, 2};
    array_sort(arr, 5, cmp_asc);
    for (int i = 0; i < 5; i++) assert(arr[i] == i + 1);

    array_sort(arr, 5, cmp_desc);
    for (int i = 0; i < 5; i++) assert(arr[i] == 5 - i);
    PASS(); tests_passed++; tests_total++;
}

static void test_string_split(void)
{
    TEST("string_split");
    char str[] = "hello,world,foo,bar";
    char *tokens[10];
    int n = string_split(str, ',', tokens, 10);
    assert(n == 4);
    assert(strcmp(tokens[0], "hello") == 0);
    assert(strcmp(tokens[1], "world") == 0);
    assert(strcmp(tokens[2], "foo") == 0);
    assert(strcmp(tokens[3], "bar") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_list_append(void)
{
    TEST("list_append");
    node_t *head = NULL;
    list_append(&head, 10);
    list_append(&head, 20);
    list_append(&head, 30);
    assert(head != NULL);
    assert(head->data == 10);
    assert(head->next->data == 20);
    assert(head->next->next->data == 30);
    assert(head->next->next->next == NULL);
    list_free(&head);
    assert(head == NULL);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Pointer & Memory Tests ===\n\n");

    test_ptr_swap();
    test_array_reverse();
    test_array_max();
    test_array_map();
    test_array_sort();
    test_string_split();
    test_list_append();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
