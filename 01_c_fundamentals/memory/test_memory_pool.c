/**
 * Test suite for memory pool allocator.
 * Compile: gcc -Wall -Wextra -o test_mempool memory_pool.c test_memory_pool.c
 */
#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include "memory_pool.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

#define BLOCK_SIZE 32
#define NUM_BLOCKS 10
static uint8_t raw_pool[BLOCK_SIZE * NUM_BLOCKS];

static void test_pool_init(void)
{
    TEST("pool_init");
    mem_pool_t pool;
    int ret = pool_init(&pool, raw_pool, sizeof(raw_pool), BLOCK_SIZE);
    assert(ret == 0);
    assert(pool.num_blocks == NUM_BLOCKS);
    assert(pool.used_blocks == 0);
    assert(pool_available(&pool) == NUM_BLOCKS);
    PASS(); tests_passed++; tests_total++;
}

static void test_alloc_and_free(void)
{
    TEST("alloc_and_free");
    mem_pool_t pool;
    pool_init(&pool, raw_pool, sizeof(raw_pool), BLOCK_SIZE);

    void *blocks[NUM_BLOCKS];
    for (int i = 0; i < NUM_BLOCKS; i++) {
        blocks[i] = pool_alloc(&pool);
        assert(blocks[i] != NULL);
    }
    assert(pool_available(&pool) == 0);

    /* Pool exhausted */
    assert(pool_alloc(&pool) == NULL);

    /* Free all */
    for (int i = 0; i < NUM_BLOCKS; i++) {
        pool_free(&pool, blocks[i]);
    }
    assert(pool_available(&pool) == NUM_BLOCKS);
    PASS(); tests_passed++; tests_total++;
}

static void test_alloc_free_reuse(void)
{
    TEST("alloc_free_reuse");
    mem_pool_t pool;
    pool_init(&pool, raw_pool, sizeof(raw_pool), BLOCK_SIZE);

    void *a = pool_alloc(&pool);
    void *b = pool_alloc(&pool);
    assert(a != b);
    assert(pool_available(&pool) == NUM_BLOCKS - 2);

    pool_free(&pool, a);
    assert(pool_available(&pool) == NUM_BLOCKS - 1);

    /* Should get back the same block (LIFO free list) */
    void *c = pool_alloc(&pool);
    assert(c == a);
    assert(pool_available(&pool) == NUM_BLOCKS - 2);

    pool_free(&pool, b);
    pool_free(&pool, c);
    PASS(); tests_passed++; tests_total++;
}

static void test_block_alignment(void)
{
    TEST("block_alignment");
    mem_pool_t pool;
    pool_init(&pool, raw_pool, sizeof(raw_pool), BLOCK_SIZE);

    void *a = pool_alloc(&pool);
    void *b = pool_alloc(&pool);

    /* Blocks should be BLOCK_SIZE apart */
    ptrdiff_t diff = (uint8_t *)b - (uint8_t *)a;
    assert(diff == BLOCK_SIZE || diff == -BLOCK_SIZE);
    pool_free(&pool, a);
    pool_free(&pool, b);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Memory Pool Tests ===\n\n");

    test_pool_init();
    test_alloc_and_free();
    test_alloc_free_reuse();
    test_block_alignment();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
