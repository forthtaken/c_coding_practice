/**
 * Memory Pool Allocator - Common Embedded Interview Question
 *
 * Implement a simple fixed-size block memory pool allocator.
 * This is a very common question for firmware/embedded interviews
 * because dynamic allocation (malloc) is often avoided in embedded systems.
 *
 * The pool pre-allocates a fixed buffer and hands out fixed-size blocks.
 * Free blocks are tracked using a free list embedded in the blocks themselves.
 */
#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <stddef.h>

typedef struct {
    void *pool;          /* Pointer to the raw memory buffer */
    void *free_list;     /* Head of the free block linked list */
    size_t block_size;   /* Size of each block */
    size_t num_blocks;   /* Total number of blocks */
    size_t used_blocks;  /* Number of currently allocated blocks */
} mem_pool_t;

/*
 * Initialize a memory pool.
 * pool_buf: pre-allocated buffer (user provides this)
 * buf_size: total size of pool_buf in bytes
 * block_size: size of each allocation block (must be >= sizeof(void*))
 *
 * Returns 0 on success, -1 on error.
 */
int pool_init(mem_pool_t *pool, void *pool_buf, size_t buf_size, size_t block_size);

/*
 * Allocate one block from the pool.
 * Returns pointer to the block, or NULL if pool is exhausted.
 */
void *pool_alloc(mem_pool_t *pool);

/*
 * Free a block back to the pool.
 * The block must have been previously allocated from this pool.
 */
void pool_free(mem_pool_t *pool, void *block);

/*
 * Return the number of free blocks remaining.
 */
size_t pool_available(const mem_pool_t *pool);

#endif /* MEMORY_POOL_H */
