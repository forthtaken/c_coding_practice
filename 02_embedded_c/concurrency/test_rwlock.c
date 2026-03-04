/**
 * Test suite for reader-writer lock.
 * Compile: gcc -Wall -Wextra -pthread -o test_rwlock rwlock.c test_rwlock.c
 */
#include <stdio.h>
#include <assert.h>
#include <pthread.h>
#include <unistd.h>
#include "rwlock.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

/* Shared state protected by rwlock */
static rwlock_t rw;
static int shared_value = 0;

static void test_basic_readwrite(void)
{
    TEST("basic_read_write");
    rwlock_init(&rw);

    rwlock_write_lock(&rw);
    shared_value = 42;
    rwlock_write_unlock(&rw);

    rwlock_read_lock(&rw);
    assert(shared_value == 42);
    rwlock_read_unlock(&rw);

    rwlock_destroy(&rw);
    PASS(); tests_passed++; tests_total++;
}

static void test_multiple_readers(void)
{
    TEST("multiple_readers");
    rwlock_init(&rw);
    shared_value = 100;

    /* Multiple read locks should work simultaneously */
    rwlock_read_lock(&rw);
    rwlock_read_lock(&rw);
    rwlock_read_lock(&rw);
    assert(shared_value == 100);
    rwlock_read_unlock(&rw);
    rwlock_read_unlock(&rw);
    rwlock_read_unlock(&rw);

    rwlock_destroy(&rw);
    PASS(); tests_passed++; tests_total++;
}

/* ---- Multi-threaded test ---- */

#define NUM_READERS 8
#define NUM_WRITERS 2
#define READ_ITERS  10000
#define WRITE_ITERS 5000

static volatile int thread_errors = 0;

static void *reader_fn(void *arg)
{
    (void)arg;
    for (int i = 0; i < READ_ITERS; i++) {
        rwlock_read_lock(&rw);
        int val = shared_value;
        /* Value should always be even (writers always write even numbers) */
        if (val % 2 != 0)
            __sync_fetch_and_add(&thread_errors, 1);
        rwlock_read_unlock(&rw);
    }
    return NULL;
}

static void *writer_fn(void *arg)
{
    (void)arg;
    for (int i = 0; i < WRITE_ITERS; i++) {
        rwlock_write_lock(&rw);
        /* Write an odd intermediate value, then even final value.
         * If a reader sees the odd value, the lock is broken. */
        shared_value = i * 2 + 1;  /* odd (intermediate) */
        shared_value = i * 2 + 2;  /* even (final) */
        rwlock_write_unlock(&rw);
    }
    return NULL;
}

static void test_concurrent(void)
{
    TEST("concurrent_readers_writers");
    rwlock_init(&rw);
    shared_value = 0;
    thread_errors = 0;

    pthread_t readers[NUM_READERS];
    pthread_t writers[NUM_WRITERS];

    for (int i = 0; i < NUM_READERS; i++)
        pthread_create(&readers[i], NULL, reader_fn, NULL);
    for (int i = 0; i < NUM_WRITERS; i++)
        pthread_create(&writers[i], NULL, writer_fn, NULL);

    for (int i = 0; i < NUM_READERS; i++)
        pthread_join(readers[i], NULL);
    for (int i = 0; i < NUM_WRITERS; i++)
        pthread_join(writers[i], NULL);

    assert(thread_errors == 0);
    rwlock_destroy(&rw);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Reader-Writer Lock Tests ===\n\n");

    test_basic_readwrite();
    test_multiple_readers();
    test_concurrent();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
