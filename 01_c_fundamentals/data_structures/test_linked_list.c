/**
 * Test suite for linked list exercises.
 * Compile: gcc -Wall -Wextra -o test_list linked_list.c test_linked_list.c
 */
#include <stdio.h>
#include <assert.h>
#include "linked_list.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_create_and_push(void)
{
    TEST("create_and_push");
    list_node_t *head = NULL;
    head = list_push(head, 3);
    head = list_push(head, 2);
    head = list_push(head, 1);
    assert(head->val == 1);
    assert(head->next->val == 2);
    assert(head->next->next->val == 3);
    assert(list_length(head) == 3);
    list_free(head);
    PASS(); tests_passed++; tests_total++;
}

static void test_from_array(void)
{
    TEST("list_from_array");
    int arr[] = {10, 20, 30, 40};
    list_node_t *head = list_from_array(arr, 4);
    assert(head->val == 10);
    assert(head->next->val == 20);
    assert(head->next->next->val == 30);
    assert(head->next->next->next->val == 40);
    list_free(head);
    PASS(); tests_passed++; tests_total++;
}

static void test_reverse(void)
{
    TEST("list_reverse");
    int arr[] = {1, 2, 3, 4, 5};
    list_node_t *head = list_from_array(arr, 5);
    head = list_reverse(head);
    assert(head->val == 5);
    assert(head->next->val == 4);
    assert(head->next->next->val == 3);
    list_free(head);
    PASS(); tests_passed++; tests_total++;
}

static void test_has_cycle(void)
{
    TEST("list_has_cycle");
    int arr[] = {1, 2, 3, 4};
    list_node_t *head = list_from_array(arr, 4);
    assert(list_has_cycle(head) == 0);

    /* Create a cycle: 4 -> 2 */
    list_node_t *tail = head->next->next->next;
    tail->next = head->next;
    assert(list_has_cycle(head) == 1);

    /* Break cycle for cleanup */
    tail->next = NULL;
    list_free(head);
    PASS(); tests_passed++; tests_total++;
}

static void test_find_middle(void)
{
    TEST("list_find_middle");
    int arr[] = {1, 2, 3, 4, 5};
    list_node_t *head = list_from_array(arr, 5);
    assert(list_find_middle(head)->val == 3);
    list_free(head);

    int arr2[] = {1, 2, 3, 4};
    head = list_from_array(arr2, 4);
    assert(list_find_middle(head)->val == 3); /* second middle for even */
    list_free(head);
    PASS(); tests_passed++; tests_total++;
}

static void test_merge_sorted(void)
{
    TEST("list_merge_sorted");
    int a[] = {1, 3, 5};
    int b[] = {2, 4, 6};
    list_node_t *l1 = list_from_array(a, 3);
    list_node_t *l2 = list_from_array(b, 3);
    list_node_t *merged = list_merge_sorted(l1, l2);
    list_node_t *p = merged;
    for (int i = 1; i <= 6; i++) {
        assert(p->val == i);
        p = p->next;
    }
    list_free(merged);
    PASS(); tests_passed++; tests_total++;
}

static void test_remove_nth_from_end(void)
{
    TEST("remove_nth_from_end");
    int arr[] = {1, 2, 3, 4, 5};
    list_node_t *head = list_from_array(arr, 5);
    head = list_remove_nth_from_end(head, 2); /* remove 4 */
    assert(list_length(head) == 4);
    assert(head->next->next->val == 3);
    assert(head->next->next->next->val == 5);
    list_free(head);

    /* Remove head */
    int arr2[] = {1};
    head = list_from_array(arr2, 1);
    head = list_remove_nth_from_end(head, 1);
    assert(head == NULL);
    PASS(); tests_passed++; tests_total++;
}

static void test_is_palindrome(void)
{
    TEST("list_is_palindrome");
    int a[] = {1, 2, 3, 2, 1};
    list_node_t *head = list_from_array(a, 5);
    assert(list_is_palindrome(head) == 1);
    list_free(head);

    int b[] = {1, 2, 3};
    head = list_from_array(b, 3);
    assert(list_is_palindrome(head) == 0);
    list_free(head);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Linked List Tests ===\n\n");

    test_create_and_push();
    test_from_array();
    test_reverse();
    test_has_cycle();
    test_find_middle();
    test_merge_sorted();
    test_remove_nth_from_end();
    test_is_palindrome();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
