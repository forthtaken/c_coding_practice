/**
 * Thread-Safe Queue - Implementation
 *
 * TODO: Implement all functions using pthreads.
 *
 * Compile: gcc -Wall -Wextra -pthread -o test_tsq thread_safe_queue.c test_thread_safe_queue.c
 */
#include "thread_safe_queue.h"
#include <string.h>

int tsq_init(tsqueue_t *q, size_t capacity)
{
    /*
     * TODO:
     * 1. Validate capacity <= TSQ_MAX_SIZE
     * 2. Zero out data, set head=tail=count=0, capacity
     * 3. Initialize mutex and both condition variables
     *    pthread_mutex_init(&q->lock, NULL)
     *    pthread_cond_init(&q->not_empty, NULL)
     *    pthread_cond_init(&q->not_full, NULL)
     */
    (void)q; (void)capacity;
    return -1;
}

void tsq_destroy(tsqueue_t *q)
{
    /*
     * TODO:
     * pthread_mutex_destroy(&q->lock)
     * pthread_cond_destroy(&q->not_empty)
     * pthread_cond_destroy(&q->not_full)
     */
    (void)q;
}

int tsq_enqueue(tsqueue_t *q, int item)
{
    /*
     * TODO:
     * 1. pthread_mutex_lock(&q->lock)
     * 2. while (q->count == q->capacity)
     *        pthread_cond_wait(&q->not_full, &q->lock);
     *    NOTE: Use while, NOT if! Spurious wakeups can happen.
     * 3. q->data[q->tail] = item
     * 4. q->tail = (q->tail + 1) % q->capacity
     * 5. q->count++
     * 6. pthread_cond_signal(&q->not_empty)  // wake up a waiting consumer
     * 7. pthread_mutex_unlock(&q->lock)
     */
    (void)q; (void)item;
    return -1;
}

int tsq_dequeue(tsqueue_t *q, int *item)
{
    /*
     * TODO:
     * 1. pthread_mutex_lock(&q->lock)
     * 2. while (q->count == 0)
     *        pthread_cond_wait(&q->not_empty, &q->lock);
     * 3. *item = q->data[q->head]
     * 4. q->head = (q->head + 1) % q->capacity
     * 5. q->count--
     * 6. pthread_cond_signal(&q->not_full)  // wake up a waiting producer
     * 7. pthread_mutex_unlock(&q->lock)
     */
    (void)q; (void)item;
    return -1;
}

int tsq_try_enqueue(tsqueue_t *q, int item)
{
    /*
     * TODO: Like enqueue but return -1 immediately if full (don't block).
     * Use pthread_mutex_lock, check count, return -1 if full, unlock.
     */
    (void)q; (void)item;
    return -1;
}

int tsq_try_dequeue(tsqueue_t *q, int *item)
{
    /*
     * TODO: Like dequeue but return -1 immediately if empty (don't block).
     */
    (void)q; (void)item;
    return -1;
}

size_t tsq_count(tsqueue_t *q)
{
    /*
     * TODO: Lock, read count, unlock, return.
     * Even reading count needs the lock for correctness.
     */
    (void)q;
    return 0;
}

int tsq_is_empty(tsqueue_t *q)
{
    /* TODO */
    (void)q;
    return 1;
}
