/**
 * Thread-Safe Queue - Concurrency Interview Practice
 *
 * Implement a bounded, thread-safe queue using pthreads.
 * This is the classic producer-consumer pattern.
 *
 * Key concepts tested:
 * - mutex for mutual exclusion
 * - condition variables for signaling (not busy-waiting)
 * - Bounded buffer (blocking on full/empty)
 * - Proper lock ordering to avoid deadlock
 *
 * Interview questions:
 * - "Implement a thread-safe queue."
 * - "What happens if you signal without holding the lock?"
 * - "Why use while() instead of if() when waiting on a condition variable?"
 * - "What is a spurious wakeup?"
 */
#ifndef THREAD_SAFE_QUEUE_H
#define THREAD_SAFE_QUEUE_H

#include <pthread.h>
#include <stddef.h>

#define TSQ_MAX_SIZE 64

typedef struct {
    int data[TSQ_MAX_SIZE];
    size_t head;            /* Read index */
    size_t tail;            /* Write index */
    size_t count;           /* Current number of items */
    size_t capacity;        /* Max items (<=TSQ_MAX_SIZE) */

    pthread_mutex_t lock;
    pthread_cond_t  not_empty;  /* Signal when item added to empty queue */
    pthread_cond_t  not_full;   /* Signal when item removed from full queue */
} tsqueue_t;

/* Initialize the queue with given capacity (must be <= TSQ_MAX_SIZE) */
int tsq_init(tsqueue_t *q, size_t capacity);

/* Destroy the queue (free mutex/condvars) */
void tsq_destroy(tsqueue_t *q);

/*
 * Enqueue an item. Blocks if queue is full.
 * Returns 0 on success.
 *
 * Implementation:
 * 1. Lock mutex
 * 2. While queue is full, wait on not_full condition
 * 3. Add item to queue
 * 4. Signal not_empty condition
 * 5. Unlock mutex
 */
int tsq_enqueue(tsqueue_t *q, int item);

/*
 * Dequeue an item. Blocks if queue is empty.
 * Returns 0 on success, stores item in *item.
 *
 * Implementation:
 * 1. Lock mutex
 * 2. While queue is empty, wait on not_empty condition
 * 3. Remove item from queue
 * 4. Signal not_full condition
 * 5. Unlock mutex
 */
int tsq_dequeue(tsqueue_t *q, int *item);

/*
 * Try to enqueue without blocking.
 * Returns 0 on success, -1 if queue is full.
 */
int tsq_try_enqueue(tsqueue_t *q, int item);

/*
 * Try to dequeue without blocking.
 * Returns 0 on success, -1 if queue is empty.
 */
int tsq_try_dequeue(tsqueue_t *q, int *item);

/* Return current number of items (thread-safe) */
size_t tsq_count(tsqueue_t *q);

/* Check if empty (thread-safe) */
int tsq_is_empty(tsqueue_t *q);

#endif /* THREAD_SAFE_QUEUE_H */
