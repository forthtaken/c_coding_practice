/**
 * Reader-Writer Lock - Advanced Concurrency
 *
 * Implement a reader-writer lock from scratch using mutexes and condvars.
 * Multiple readers can hold the lock simultaneously, but writers get
 * exclusive access.
 *
 * Interview questions:
 * - "What's the difference between a mutex and a reader-writer lock?"
 * - "How do you prevent writer starvation?"
 * - "Implement a reader-writer lock using only mutexes and condition variables."
 */
#ifndef RWLOCK_H
#define RWLOCK_H

#include <pthread.h>

typedef struct {
    pthread_mutex_t lock;
    pthread_cond_t  readers_ok;  /* Signal when writers release */
    pthread_cond_t  writer_ok;   /* Signal when all readers release */
    int readers;                 /* Number of active readers */
    int writers;                 /* Number of active writers (0 or 1) */
    int waiting_writers;         /* Number of writers waiting */
} rwlock_t;

/* Initialize the rwlock */
int rwlock_init(rwlock_t *rw);

/* Destroy the rwlock */
void rwlock_destroy(rwlock_t *rw);

/*
 * Acquire read lock.
 * Blocks if a writer holds the lock or writers are waiting
 * (to prevent writer starvation).
 */
void rwlock_read_lock(rwlock_t *rw);

/* Release read lock */
void rwlock_read_unlock(rwlock_t *rw);

/*
 * Acquire write lock.
 * Blocks until all readers and the current writer (if any) release.
 */
void rwlock_write_lock(rwlock_t *rw);

/* Release write lock */
void rwlock_write_unlock(rwlock_t *rw);

#endif /* RWLOCK_H */
