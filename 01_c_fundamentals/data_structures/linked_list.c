/**
 * Linked List - Implementations
 *
 * TODO: Implement all functions.
 *
 * Compile: gcc -Wall -Wextra -o test_list linked_list.c test_linked_list.c
 */
#include <stdlib.h>
#include <stdio.h>
#include "linked_list.h"

list_node_t *list_create_node(int val)
{
    /* TODO: malloc a node, set val and next=NULL */
    (void)val;
    return NULL;
}

list_node_t *list_push(list_node_t *head, int val)
{
    /* TODO: Insert at head, return new head */
    (void)head; (void)val;
    return NULL;
}

list_node_t *list_reverse(list_node_t *head)
{
    /*
     * TODO: Reverse in-place using three pointers: prev, curr, next
     * This is the #1 most asked linked list question.
     */
    (void)head;
    return NULL;
}

int list_has_cycle(list_node_t *head)
{
    /*
     * TODO: Floyd's cycle detection (tortoise and hare)
     * slow moves 1 step, fast moves 2 steps.
     * If they meet, there's a cycle.
     */
    (void)head;
    return 0;
}

list_node_t *list_find_middle(list_node_t *head)
{
    /*
     * TODO: Use slow/fast pointers.
     * When fast reaches end, slow is at middle.
     */
    (void)head;
    return NULL;
}

list_node_t *list_merge_sorted(list_node_t *l1, list_node_t *l2)
{
    /*
     * TODO: Merge two sorted lists into one sorted list.
     * Use a dummy head node to simplify the logic.
     */
    (void)l1; (void)l2;
    return NULL;
}

list_node_t *list_remove_nth_from_end(list_node_t *head, int n)
{
    /*
     * TODO: Use two pointers separated by n nodes.
     * When the front pointer reaches the end,
     * the back pointer is at the node to remove.
     */
    (void)head; (void)n;
    return NULL;
}

int list_is_palindrome(list_node_t *head)
{
    /*
     * TODO: Find middle, reverse second half, compare, restore.
     * Combines multiple techniques: find middle + reverse + compare.
     */
    (void)head;
    return 0;
}

void list_free(list_node_t *head)
{
    /* TODO: Free all nodes */
    (void)head;
}

list_node_t *list_from_array(int *arr, int len)
{
    /* TODO: Build list from array, maintaining order */
    (void)arr; (void)len;
    return NULL;
}

int list_length(list_node_t *head)
{
    /* TODO */
    (void)head;
    return 0;
}
