/**
 * Memory Pool Allocator - Implementation
 *
 * TODO: Implement all functions.
 *
 * Key insight: Each free block stores a pointer to the next free block
 * (an intrusive free list). When a block is allocated, it's removed
 * from the free list. When freed, it's added back.
 *
 * Compile: gcc -Wall -Wextra -o test_mempool memory_pool.c test_memory_pool.c
 */
#include "memory_pool.h"
#include <string.h>

int pool_init(mem_pool_t *pool, void *pool_buf, size_t buf_size, size_t block_size)
{
    /*
     * TODO:
     * 1. Validate inputs (block_size >= sizeof(void*), buf_size >= block_size)
     * 2. Calculate num_blocks = buf_size / block_size
     * 3. Initialize the free list: chain all blocks together
     *    Each block's first sizeof(void*) bytes point to the next free block.
     *    Last block points to NULL.
     * 4. Set pool fields.
     */
    (void)pool; (void)pool_buf; (void)buf_size; (void)block_size;
    return -1;
}

void *pool_alloc(mem_pool_t *pool)
{
    /*
     * TODO:
     * 1. If free_list is NULL, return NULL (pool exhausted)
     * 2. Remove head of free list
     * 3. Increment used_blocks
     * 4. Return the block
     */
    (void)pool;
    return NULL;
}

void pool_free(mem_pool_t *pool, void *block)
{
    /*
     * TODO:
     * 1. Insert block at head of free list
     * 2. Decrement used_blocks
     */
    (void)pool; (void)block;
}

size_t pool_available(const mem_pool_t *pool)
{
    /* TODO */
    (void)pool;
    return 0;
}
