/**
 * Linked List - Interview Classics
 *
 * Singly linked list operations that come up in almost every C interview.
 */
#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct list_node {
    int val;
    struct list_node *next;
} list_node_t;

/* Create a new node with given value */
list_node_t *list_create_node(int val);

/* Insert at head. Returns new head. */
list_node_t *list_push(list_node_t *head, int val);

/* Reverse the linked list. Returns new head. */
list_node_t *list_reverse(list_node_t *head);

/* Detect if the list has a cycle. Return 1 if cycle exists, 0 otherwise. */
int list_has_cycle(list_node_t *head);

/* Find the middle node (for even length, return the second middle).
 * Use the slow/fast pointer technique. */
list_node_t *list_find_middle(list_node_t *head);

/* Merge two sorted lists into one sorted list. Returns new head. */
list_node_t *list_merge_sorted(list_node_t *l1, list_node_t *l2);

/* Remove the nth node from the end (1-indexed). Returns new head. */
list_node_t *list_remove_nth_from_end(list_node_t *head, int n);

/* Check if the list is a palindrome. Return 1 if yes, 0 if no. */
int list_is_palindrome(list_node_t *head);

/* Free all nodes */
void list_free(list_node_t *head);

/* Helper: build a list from an array. Returns head. */
list_node_t *list_from_array(int *arr, int len);

/* Helper: get list length */
int list_length(list_node_t *head);

#endif /* LINKED_LIST_H */
