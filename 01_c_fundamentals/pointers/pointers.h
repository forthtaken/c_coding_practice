/**
 * Pointers & Memory - Interview Practice
 *
 * These exercises cover pointer fundamentals that every embedded
 * engineer must know cold.
 */
#ifndef POINTERS_H
#define POINTERS_H

#include <stddef.h>

/* ---- Pointer Basics ---- */

/* Swap two integers using pointers */
void ptr_swap(int *a, int *b);

/* Reverse an array in-place using pointer arithmetic (no indexing []) */
void array_reverse(int *arr, int len);

/* Return a pointer to the max element in the array */
int *array_max(int *arr, int len);

/* ---- Function Pointers ---- */

/* Apply a function to each element of an array (like map) */
void array_map(int *arr, int len, int (*fn)(int));

/* Sort using a comparator function pointer (implement bubble sort) */
void array_sort(int *arr, int len, int (*cmp)(int, int));

/* ---- Double Pointers ---- */

/*
 * Split a string into tokens by a delimiter.
 * Returns number of tokens found.
 * tokens[] will point into the original (modified) string.
 * Similar to how strtok works internally.
 */
int string_split(char *str, char delim, char **tokens, int max_tokens);

/* ---- Struct & Pointers ---- */

typedef struct node {
    int data;
    struct node *next;
} node_t;

/* Append a new node with value `data` to the end of the list.
 * head is a double pointer so we can modify the head if list is empty. */
void list_append(node_t **head, int data);

/* Free all nodes in the list, set *head to NULL */
void list_free(node_t **head);

/* Print the list: "1 -> 2 -> 3 -> NULL\n" */
void list_print(const node_t *head);

/* ---- Tricky Pointer Questions ---- */

/*
 * What does this print? (Explain in comments, then verify)
 *
 * int arr[5] = {10, 20, 30, 40, 50};
 * int *p = arr;
 * printf("%d\n", *(p + 3));
 * printf("%d\n", *p++);
 * printf("%d\n", *p);
 * printf("%d\n", *(arr + 4));
 *
 * int a[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
 * int (*q)[3] = a;
 * printf("%d\n", q[1][2]);
 * printf("%d\n", *(*(q+2)+1));
 */

#endif /* POINTERS_H */
