/**
 * Hash Table - Implementation
 *
 * TODO: Implement all functions.
 *
 * Compile: gcc -Wall -Wextra -o test_ht hashtable.c test_hashtable.c
 */
#include <stdlib.h>
#include <string.h>
#include "hashtable.h"

unsigned long hash_djb2(const char *str)
{
    /*
     * TODO: Implement djb2 hash function.
     * unsigned long hash = 5381;
     * int c;
     * while ((c = *str++))
     *     hash = ((hash << 5) + hash) + c;  // hash * 33 + c
     * return hash;
     */
    (void)str;
    return 0;
}

hashtable_t *ht_create(size_t initial_size)
{
    /*
     * TODO:
     * 1. Allocate hashtable_t struct
     * 2. Allocate array of initial_size bucket pointers (all NULL)
     * 3. Set num_buckets, count=0, max_load_factor=0.75
     */
    (void)initial_size;
    return NULL;
}

void ht_destroy(hashtable_t *ht)
{
    /*
     * TODO:
     * 1. For each bucket, walk the chain and free each entry (key + entry)
     * 2. Free the buckets array
     * 3. Free the hashtable struct
     */
    (void)ht;
}

int ht_set(hashtable_t *ht, const char *key, int value)
{
    /*
     * TODO:
     * 1. Compute bucket index: hash_djb2(key) % num_buckets
     * 2. Search chain for existing key (strcmp)
     * 3. If found, update value and return 0
     * 4. If not found, create new entry at head of chain
     * 5. Check load factor, resize if needed (double the size)
     */
    (void)ht; (void)key; (void)value;
    return -1;
}

int *ht_get(hashtable_t *ht, const char *key)
{
    /*
     * TODO:
     * 1. Compute bucket index
     * 2. Walk chain, strcmp each key
     * 3. Return &entry->value if found, NULL otherwise
     */
    (void)ht; (void)key;
    return NULL;
}

int ht_delete(hashtable_t *ht, const char *key)
{
    /*
     * TODO:
     * 1. Compute bucket index
     * 2. Walk chain with prev pointer to handle unlinking
     * 3. Free the entry's key and the entry itself
     * 4. Decrement count
     */
    (void)ht; (void)key;
    return -1;
}

size_t ht_count(const hashtable_t *ht)
{
    /* TODO */
    (void)ht;
    return 0;
}

int ht_resize(hashtable_t *ht, size_t new_size)
{
    /*
     * TODO:
     * 1. Allocate new buckets array
     * 2. Rehash all existing entries into new buckets
     * 3. Free old buckets array (but NOT the entries themselves)
     * 4. Update ht->buckets and ht->num_buckets
     *
     * This is the trickiest part — be careful with the chain pointers.
     */
    (void)ht; (void)new_size;
    return -1;
}

void ht_foreach(hashtable_t *ht, void (*fn)(const char *key, int value, void *user_data), void *user_data)
{
    /* TODO: Iterate all buckets and all entries in each chain */
    (void)ht; (void)fn; (void)user_data;
}
