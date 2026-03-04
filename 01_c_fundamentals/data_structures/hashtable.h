/**
 * Hash Table - Interview Practice
 *
 * Implement a hash table with separate chaining (linked list per bucket).
 * This is one of the most common data structure interview questions.
 *
 * Features:
 * - String keys, integer values
 * - Separate chaining for collision resolution
 * - Dynamic resizing when load factor exceeds threshold
 */
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stddef.h>

typedef struct ht_entry {
    char *key;               /* Dynamically allocated copy of key */
    int value;
    struct ht_entry *next;   /* Next entry in chain (collision) */
} ht_entry_t;

typedef struct {
    ht_entry_t **buckets;    /* Array of bucket pointers */
    size_t num_buckets;      /* Current number of buckets */
    size_t count;            /* Number of entries stored */
    float max_load_factor;   /* Resize when count/num_buckets > this */
} hashtable_t;

/*
 * Hash function: djb2 by Dan Bernstein.
 * This is simple and effective. Know at least one hash function for interviews.
 */
unsigned long hash_djb2(const char *str);

/* Create a new hash table with initial_size buckets. Returns NULL on failure. */
hashtable_t *ht_create(size_t initial_size);

/* Destroy the hash table and free all memory. */
void ht_destroy(hashtable_t *ht);

/*
 * Insert or update a key-value pair.
 * If key already exists, update the value.
 * Returns 0 on success, -1 on failure.
 */
int ht_set(hashtable_t *ht, const char *key, int value);

/*
 * Look up a key. Returns pointer to the value, or NULL if not found.
 * The pointer is valid until the next ht_set or ht_delete call.
 */
int *ht_get(hashtable_t *ht, const char *key);

/*
 * Delete a key. Returns 0 if deleted, -1 if not found.
 */
int ht_delete(hashtable_t *ht, const char *key);

/* Return current number of entries. */
size_t ht_count(const hashtable_t *ht);

/*
 * Resize the hash table to new_size buckets.
 * All entries are rehashed. Returns 0 on success, -1 on failure.
 */
int ht_resize(hashtable_t *ht, size_t new_size);

/*
 * Iterate over all entries. Calls fn(key, value, user_data) for each.
 */
void ht_foreach(hashtable_t *ht, void (*fn)(const char *key, int value, void *user_data), void *user_data);

#endif /* HASHTABLE_H */
