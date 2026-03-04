/**
 * Reader-Writer Lock - Implementation
 *
 * TODO: Implement all functions.
 *
 * Compile: gcc -Wall -Wextra -pthread -o test_rwlock rwlock.c test_rwlock.c
 */
#include "rwlock.h"

int rwlock_init(rwlock_t *rw)
{
    /*
     * TODO:
     * 1. Init mutex and both condvars
     * 2. Set readers=0, writers=0, waiting_writers=0
     */
    (void)rw;
    return -1;
}

void rwlock_destroy(rwlock_t *rw)
{
    /* TODO: Destroy mutex and condvars */
    (void)rw;
}

void rwlock_read_lock(rwlock_t *rw)
{
    /*
     * TODO:
     * 1. Lock mutex
     * 2. While (writers > 0 || waiting_writers > 0) -> wait on readers_ok
     *    The waiting_writers check prevents writer starvation:
     *    new readers yield to waiting writers.
     * 3. readers++
     * 4. Unlock mutex
     */
    (void)rw;
}

void rwlock_read_unlock(rwlock_t *rw)
{
    /*
     * TODO:
     * 1. Lock mutex
     * 2. readers--
     * 3. If readers == 0 and waiting_writers > 0, signal writer_ok
     * 4. Unlock mutex
     */
    (void)rw;
}

void rwlock_write_lock(rwlock_t *rw)
{
    /*
     * TODO:
     * 1. Lock mutex
     * 2. waiting_writers++
     * 3. While (readers > 0 || writers > 0) -> wait on writer_ok
     * 4. waiting_writers--
     * 5. writers = 1
     * 6. Unlock mutex
     */
    (void)rw;
}

void rwlock_write_unlock(rwlock_t *rw)
{
    /*
     * TODO:
     * 1. Lock mutex
     * 2. writers = 0
     * 3. If waiting_writers > 0, signal writer_ok (prefer writers)
     *    Else, broadcast readers_ok (wake all waiting readers)
     * 4. Unlock mutex
     */
    (void)rw;
}
