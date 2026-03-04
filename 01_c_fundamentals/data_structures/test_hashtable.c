/**
 * Test suite for hash table.
 * Compile: gcc -Wall -Wextra -o test_ht hashtable.c test_hashtable.c
 */
#include <stdio.h>
#include <assert.h>
#include "hashtable.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_create_destroy(void)
{
    TEST("create_destroy");
    hashtable_t *ht = ht_create(16);
    assert(ht != NULL);
    assert(ht_count(ht) == 0);
    ht_destroy(ht);
    PASS(); tests_passed++; tests_total++;
}

static void test_set_get(void)
{
    TEST("set_get");
    hashtable_t *ht = ht_create(16);

    assert(ht_set(ht, "apple", 1) == 0);
    assert(ht_set(ht, "banana", 2) == 0);
    assert(ht_set(ht, "cherry", 3) == 0);
    assert(ht_count(ht) == 3);

    int *v;
    v = ht_get(ht, "apple");   assert(v && *v == 1);
    v = ht_get(ht, "banana");  assert(v && *v == 2);
    v = ht_get(ht, "cherry");  assert(v && *v == 3);
    v = ht_get(ht, "durian");  assert(v == NULL);

    ht_destroy(ht);
    PASS(); tests_passed++; tests_total++;
}

static void test_update(void)
{
    TEST("update_existing_key");
    hashtable_t *ht = ht_create(16);

    ht_set(ht, "key", 100);
    assert(*ht_get(ht, "key") == 100);

    ht_set(ht, "key", 200);
    assert(*ht_get(ht, "key") == 200);
    assert(ht_count(ht) == 1); /* count should NOT increase */

    ht_destroy(ht);
    PASS(); tests_passed++; tests_total++;
}

static void test_delete(void)
{
    TEST("delete");
    hashtable_t *ht = ht_create(16);

    ht_set(ht, "a", 1);
    ht_set(ht, "b", 2);
    ht_set(ht, "c", 3);

    assert(ht_delete(ht, "b") == 0);
    assert(ht_count(ht) == 2);
    assert(ht_get(ht, "b") == NULL);
    assert(ht_get(ht, "a") != NULL);
    assert(ht_get(ht, "c") != NULL);

    /* Delete non-existent */
    assert(ht_delete(ht, "z") == -1);

    ht_destroy(ht);
    PASS(); tests_passed++; tests_total++;
}

static void test_collision(void)
{
    TEST("collision_handling");
    /* Use a very small table to force collisions */
    hashtable_t *ht = ht_create(2);

    ht_set(ht, "aaa", 1);
    ht_set(ht, "bbb", 2);
    ht_set(ht, "ccc", 3);
    ht_set(ht, "ddd", 4);

    assert(*ht_get(ht, "aaa") == 1);
    assert(*ht_get(ht, "bbb") == 2);
    assert(*ht_get(ht, "ccc") == 3);
    assert(*ht_get(ht, "ddd") == 4);

    ht_destroy(ht);
    PASS(); tests_passed++; tests_total++;
}

static void test_many_entries(void)
{
    TEST("many_entries (resize)");
    hashtable_t *ht = ht_create(4); /* Small initial size, will need to resize */

    char key[16];
    for (int i = 0; i < 100; i++) {
        snprintf(key, sizeof(key), "key_%d", i);
        assert(ht_set(ht, key, i) == 0);
    }
    assert(ht_count(ht) == 100);

    /* Verify all entries still accessible after resizes */
    for (int i = 0; i < 100; i++) {
        snprintf(key, sizeof(key), "key_%d", i);
        int *v = ht_get(ht, key);
        assert(v != NULL);
        assert(*v == i);
    }

    ht_destroy(ht);
    PASS(); tests_passed++; tests_total++;
}

static int foreach_sum;
static void sum_values(const char *key, int value, void *user_data)
{
    (void)key; (void)user_data;
    foreach_sum += value;
}

static void test_foreach(void)
{
    TEST("foreach");
    hashtable_t *ht = ht_create(16);
    ht_set(ht, "a", 10);
    ht_set(ht, "b", 20);
    ht_set(ht, "c", 30);

    foreach_sum = 0;
    ht_foreach(ht, sum_values, NULL);
    assert(foreach_sum == 60);

    ht_destroy(ht);
    PASS(); tests_passed++; tests_total++;
}

static void test_hash_function(void)
{
    TEST("hash_djb2");
    /* Just verify it produces different values for different strings */
    unsigned long h1 = hash_djb2("hello");
    unsigned long h2 = hash_djb2("world");
    unsigned long h3 = hash_djb2("hello");
    assert(h1 != h2);       /* Different strings -> different hashes (usually) */
    assert(h1 == h3);       /* Same string -> same hash (always) */
    assert(h1 != 0 && h2 != 0); /* Shouldn't be 0 for non-empty strings */
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== Hash Table Tests ===\n\n");

    test_create_destroy();
    test_set_get();
    test_update();
    test_delete();
    test_collision();
    test_many_entries();
    test_foreach();
    test_hash_function();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
