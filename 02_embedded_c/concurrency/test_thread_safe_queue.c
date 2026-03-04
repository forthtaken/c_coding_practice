/**
 * Test suite for thread-safe queue.
 * Compile: gcc -Wall -Wextra -pthread -o test_tsq thread_safe_queue.c test_thread_safe_queue.c
 */
#include <stdio.h>
#include <assert.h>
#include <pthread.h>
#include <unistd.h>
#include "thread_safe_queue.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_basic(void)
{
    TEST("basic_enqueue_dequeue");
    tsqueue_t q;
    assert(tsq_init(&q, 8) == 0);

    assert(tsq_enqueue(&q, 10) == 0);
    assert(tsq_enqueue(&q, 20) == 0);
    assert(tsq_enqueue(&q, 30) == 0);
    assert(tsq_count(&q) == 3);

    int item;
    assert(tsq_dequeue(&q, &item) == 0); assert(item == 10);
    assert(tsq_dequeue(&q, &item) == 0); assert(item == 20);
    assert(tsq_dequeue(&q, &item) == 0); assert(item == 30);
    assert(tsq_is_empty(&q));

    tsq_destroy(&q);
    PASS(); tests_passed++; tests_total++;
}

static void test_try_operations(void)
{
    TEST("try_enqueue_dequeue");
    tsqueue_t q;
    tsq_init(&q, 2);

    assert(tsq_try_enqueue(&q, 1) == 0);
    assert(tsq_try_enqueue(&q, 2) == 0);
    assert(tsq_try_enqueue(&q, 3) == -1); /* Full */

    int item;
    assert(tsq_try_dequeue(&q, &item) == 0); assert(item == 1);
    assert(tsq_try_dequeue(&q, &item) == 0); assert(item == 2);
    assert(tsq_try_dequeue(&q, &item) == -1); /* Empty */

    tsq_destroy(&q);
    PASS(); tests_passed++; tests_total++;
}

/* ---- Multi-threaded producer-consumer test ---- */

#define NUM_ITEMS     10000
#define NUM_PRODUCERS 4
#define NUM_CONSUMERS 4

static tsqueue_t shared_queue;
static int produced_sum;
static int consumed_sum;
static pthread_mutex_t sum_lock = PTHREAD_MUTEX_INITIALIZER;

static void *producer_fn(void *arg)
{
    int id = *(int *)arg;
    int local_sum = 0;
    int items_per_producer = NUM_ITEMS / NUM_PRODUCERS;

    for (int i = 0; i < items_per_producer; i++) {
        int val = id * items_per_producer + i;
        tsq_enqueue(&shared_queue, val);
        local_sum += val;
    }

    pthread_mutex_lock(&sum_lock);
    produced_sum += local_sum;
    pthread_mutex_unlock(&sum_lock);
    return NULL;
}

static void *consumer_fn(void *arg)
{
    int items_per_consumer = NUM_ITEMS / NUM_CONSUMERS;
    int local_sum = 0;
    (void)arg;

    for (int i = 0; i < items_per_consumer; i++) {
        int val;
        tsq_dequeue(&shared_queue, &val);
        local_sum += val;
    }

    pthread_mutex_lock(&sum_lock);
    consumed_sum += local_sum;
    pthread_mutex_unlock(&sum_lock);
    return NULL;
}

static void test_producer_consumer(void)
{
    TEST("producer_consumer (threads)");
    tsq_init(&shared_queue, 32);
    produced_sum = 0;
    consumed_sum = 0;

    pthread_t producers[NUM_PRODUCERS];
    pthread_t consumers[NUM_CONSUMERS];
    int ids[NUM_PRODUCERS];

    /* Start consumers first (they'll block waiting for data) */
    for (int i = 0; i < NUM_CONSUMERS; i++)
        pthread_create(&consumers[i], NULL, consumer_fn, &i);

    /* Start producers */
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        ids[i] = i;
        pthread_create(&producers[i], NULL, producer_fn, &ids[i]);
    }

    /* Wait for all to complete */
    for (int i = 0; i < NUM_PRODUCERS; i++)
        pthread_join(producers[i], NULL);
    for (int i = 0; i < NUM_CONSUMERS; i++)
        pthread_join(consumers[i], NULL);

    /* All produced items should be consumed */
    assert(tsq_is_empty(&shared_queue));
    assert(produced_sum == consumed_sum);

    tsq_destroy(&shared_queue);
    PASS(); tests_passed++; tests_total++;
}

/* ---- Wrap-around test ---- */

static void test_wraparound(void)
{
    TEST("wraparound");
    tsqueue_t q;
    tsq_init(&q, 4);

    /* Fill and drain multiple times to test index wrapping */
    for (int round = 0; round < 5; round++) {
        for (int i = 0; i < 4; i++)
            tsq_enqueue(&q, round * 10 + i);
        int item;
        for (int i = 0; i < 4; i++) {
            tsq_dequeue(&q, &item);
            assert(item == round * 10 + i);
        }
    }
    assert(tsq_is_empty(&q));

    tsq_destroy(&q);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Thread-Safe Queue Tests ===\n\n");

    test_basic();
    test_try_operations();
    test_wraparound();
    test_producer_consumer();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
