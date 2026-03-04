/**
 * Pointers & Memory - Implementations
 *
 * TODO: Implement all functions. Use pointer arithmetic where indicated.
 *
 * Compile: gcc -Wall -Wextra -o test_pointers pointers.c test_pointers.c
 */
#include <stdio.h>
#include <stdlib.h>
#include "pointers.h"

void ptr_swap(int *a, int *b)
{
    /* TODO */
    (void)a; (void)b;
}

void array_reverse(int *arr, int len)
{
    /*
     * TODO: Reverse in-place using pointer arithmetic only.
     * Do NOT use arr[i] syntax — use *(arr + i) style.
     */
    (void)arr; (void)len;
}

int *array_max(int *arr, int len)
{
    /* TODO: Return pointer to the maximum element */
    (void)arr; (void)len;
    return NULL;
}

void array_map(int *arr, int len, int (*fn)(int))
{
    /* TODO: Apply fn to each element: arr[i] = fn(arr[i]) */
    (void)arr; (void)len; (void)fn;
}

void array_sort(int *arr, int len, int (*cmp)(int, int))
{
    /*
     * TODO: Bubble sort using the comparator.
     * cmp(a, b) returns positive if a > b, negative if a < b, 0 if equal.
     */
    (void)arr; (void)len; (void)cmp;
}

int string_split(char *str, char delim, char **tokens, int max_tokens)
{
    /*
     * TODO: Split str by delim, storing pointers in tokens[].
     * Modify str in place (replace delim with '\0').
     * Return number of tokens found (up to max_tokens).
     */
    (void)str; (void)delim; (void)tokens; (void)max_tokens;
    return 0;
}

void list_append(node_t **head, int data)
{
    /* TODO: Allocate new node, append to end of list */
    (void)head; (void)data;
}

void list_free(node_t **head)
{
    /* TODO: Free all nodes, set *head = NULL */
    (void)head;
}

void list_print(const node_t *head)
{
    /* TODO: Print "1 -> 2 -> 3 -> NULL\n" */
    (void)head;
}
