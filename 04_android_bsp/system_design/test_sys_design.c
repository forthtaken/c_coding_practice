/**
 * Test suite for System Design Coding Exercises
 */

#include "sys_design_coding.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ====================================================================
 * EXERCISE 1 TESTS: EVENT LOGGER
 * ==================================================================== */

static void test_logger_basic(void)
{
    printf("  test_logger_basic...");
    event_logger_t log;
    assert(logger_init(&log, 4));

    logger_write(&log, 100, LOG_INFO, "boot started");
    logger_write(&log, 200, LOG_DEBUG, "ddr init ok");
    logger_write(&log, 300, LOG_ERROR, "sensor timeout");

    assert(logger_count(&log) == 3);

    /* Query all */
    log_entry_t results[4];
    size_t n = logger_query(&log, LOG_DEBUG, results, 4);
    assert(n == 3);
    assert(results[0].timestamp == 100);
    assert(results[1].timestamp == 200);
    assert(results[2].timestamp == 300);

    logger_destroy(&log);
    printf(" PASSED\n");
}

static void test_logger_severity_filter(void)
{
    printf("  test_logger_severity_filter...");
    event_logger_t log;
    assert(logger_init(&log, 8));

    logger_write(&log, 1, LOG_DEBUG, "dbg1");
    logger_write(&log, 2, LOG_INFO,  "info1");
    logger_write(&log, 3, LOG_WARN,  "warn1");
    logger_write(&log, 4, LOG_ERROR, "err1");
    logger_write(&log, 5, LOG_DEBUG, "dbg2");
    logger_write(&log, 6, LOG_ERROR, "err2");

    log_entry_t results[8];

    /* Only errors */
    size_t n = logger_query(&log, LOG_ERROR, results, 8);
    assert(n == 2);
    assert(results[0].timestamp == 4);
    assert(results[1].timestamp == 6);

    /* Warn and above */
    n = logger_query(&log, LOG_WARN, results, 8);
    assert(n == 3);
    assert(results[0].level == LOG_WARN);
    assert(results[1].level == LOG_ERROR);
    assert(results[2].level == LOG_ERROR);

    logger_destroy(&log);
    printf(" PASSED\n");
}

static void test_logger_overwrite(void)
{
    printf("  test_logger_overwrite...");
    event_logger_t log;
    assert(logger_init(&log, 3));  /* only 3 slots */

    logger_write(&log, 1, LOG_INFO, "one");
    logger_write(&log, 2, LOG_INFO, "two");
    logger_write(&log, 3, LOG_INFO, "three");
    logger_write(&log, 4, LOG_INFO, "four");   /* overwrites "one" */
    logger_write(&log, 5, LOG_INFO, "five");   /* overwrites "two" */

    assert(logger_count(&log) == 3);

    log_entry_t results[3];
    size_t n = logger_query(&log, LOG_DEBUG, results, 3);
    assert(n == 3);
    /* Oldest remaining is "three" */
    assert(results[0].timestamp == 3);
    assert(results[1].timestamp == 4);
    assert(results[2].timestamp == 5);
    assert(strcmp(results[0].message, "three") == 0);

    logger_destroy(&log);
    printf(" PASSED\n");
}

static void test_logger_query_limit(void)
{
    printf("  test_logger_query_limit...");
    event_logger_t log;
    assert(logger_init(&log, 8));

    for (int i = 0; i < 8; i++)
        logger_write(&log, (uint32_t)i, LOG_INFO, "msg");

    /* Only request 3 */
    log_entry_t results[3];
    size_t n = logger_query(&log, LOG_DEBUG, results, 3);
    assert(n == 3);
    assert(results[0].timestamp == 0);  /* oldest first */
    assert(results[2].timestamp == 2);

    logger_destroy(&log);
    printf(" PASSED\n");
}


/* ====================================================================
 * EXERCISE 2 TESTS: COMMAND DISPATCHER
 * ==================================================================== */

/* Sample command handlers for testing */
static int last_gpio_pin = -1;
static int last_gpio_val = -1;

static int cmd_gpio(int argc, const char *argv[])
{
    if (argc < 3) return CMD_ERROR;
    last_gpio_pin = atoi(argv[1]);
    last_gpio_val = atoi(argv[2]);
    return CMD_OK;
}

static int cmd_help_called = 0;
static int cmd_help(int argc, const char *argv[])
{
    (void)argc; (void)argv;
    cmd_help_called = 1;
    return CMD_OK;
}

static int cmd_echo(int argc, const char *argv[] __attribute__((unused)))
{
    /* Just return argc so we can verify arg parsing */
    return argc;
}

static void test_cmd_register_and_find(void)
{
    printf("  test_cmd_register_and_find...");
    cmd_table_t tbl;
    cmd_init(&tbl);

    assert(cmd_register(&tbl, "gpio", "Set GPIO pin", cmd_gpio) == CMD_OK);
    assert(cmd_register(&tbl, "help", "Show help", cmd_help) == CMD_OK);

    const cmd_entry_t *e = cmd_find(&tbl, "gpio");
    assert(e != NULL);
    assert(strcmp(e->name, "gpio") == 0);
    assert(e->handler == cmd_gpio);

    assert(cmd_find(&tbl, "nonexistent") == NULL);
    printf(" PASSED\n");
}

static void test_cmd_dispatch_basic(void)
{
    printf("  test_cmd_dispatch_basic...");
    cmd_table_t tbl;
    cmd_init(&tbl);
    cmd_register(&tbl, "gpio", "Set GPIO", cmd_gpio);
    cmd_register(&tbl, "help", "Help", cmd_help);

    last_gpio_pin = -1;
    last_gpio_val = -1;
    char line1[] = "gpio 5 1";
    assert(cmd_dispatch(&tbl, line1) == CMD_OK);
    assert(last_gpio_pin == 5);
    assert(last_gpio_val == 1);

    cmd_help_called = 0;
    char line2[] = "help";
    assert(cmd_dispatch(&tbl, line2) == CMD_OK);
    assert(cmd_help_called == 1);

    char line3[] = "reboot";
    assert(cmd_dispatch(&tbl, line3) == CMD_NOT_FOUND);

    printf(" PASSED\n");
}

static void test_cmd_dispatch_args(void)
{
    printf("  test_cmd_dispatch_args...");
    cmd_table_t tbl;
    cmd_init(&tbl);
    cmd_register(&tbl, "echo", "Echo args", cmd_echo);

    char line1[] = "echo hello world foo";
    int result = cmd_dispatch(&tbl, line1);
    assert(result == 4);  /* argc = 4: "echo", "hello", "world", "foo" */

    char line2[] = "echo";
    result = cmd_dispatch(&tbl, line2);
    assert(result == 1);  /* argc = 1: just "echo" */

    printf(" PASSED\n");
}

static void test_cmd_table_full(void)
{
    printf("  test_cmd_table_full...");
    cmd_table_t tbl;
    cmd_init(&tbl);

    for (int i = 0; i < CMD_MAX_COMMANDS; i++) {
        char name[CMD_NAME_MAX];
        snprintf(name, sizeof(name), "cmd%d", i);
        assert(cmd_register(&tbl, name, "test", cmd_help) == CMD_OK);
    }
    assert(cmd_register(&tbl, "overflow", "test", cmd_help) == CMD_TABLE_FULL);

    printf(" PASSED\n");
}

static void test_cmd_empty_line(void)
{
    printf("  test_cmd_empty_line...");
    cmd_table_t tbl;
    cmd_init(&tbl);

    char line1[] = "";
    assert(cmd_dispatch(&tbl, line1) == CMD_OK);

    char line2[] = "   ";
    assert(cmd_dispatch(&tbl, line2) == CMD_OK);

    printf(" PASSED\n");
}


/* ====================================================================
 * EXERCISE 3 TESTS: CONFIG STORE
 * ==================================================================== */

static void test_config_basic(void)
{
    printf("  test_config_basic...");
    uint8_t buf[256];
    memset(buf, 0xFF, sizeof(buf));  /* erased flash */

    config_store_t store;
    config_init(&store, buf, sizeof(buf));
    assert(config_free_space(&store) == 256);

    /* Set a value */
    const char *val = "hello";
    assert(config_set(&store, "greeting", val, strlen(val)) == CONFIG_OK);

    /* Get it back */
    char out[64];
    size_t out_len;
    assert(config_get(&store, "greeting", out, sizeof(out), &out_len) == CONFIG_OK);
    assert(out_len == 5);
    assert(memcmp(out, "hello", 5) == 0);

    /* Key not found */
    assert(config_get(&store, "missing", out, sizeof(out), &out_len) == CONFIG_NOT_FOUND);

    printf(" PASSED\n");
}

static void test_config_overwrite(void)
{
    printf("  test_config_overwrite...");
    uint8_t buf[256];
    memset(buf, 0xFF, sizeof(buf));

    config_store_t store;
    config_init(&store, buf, sizeof(buf));

    assert(config_set(&store, "key1", "aaa", 3) == CONFIG_OK);
    assert(config_set(&store, "key1", "bbbbb", 5) == CONFIG_OK);

    char out[64];
    size_t out_len;
    assert(config_get(&store, "key1", out, sizeof(out), &out_len) == CONFIG_OK);
    assert(out_len == 5);
    assert(memcmp(out, "bbbbb", 5) == 0);

    printf(" PASSED\n");
}

static void test_config_delete(void)
{
    printf("  test_config_delete...");
    uint8_t buf[256];
    memset(buf, 0xFF, sizeof(buf));

    config_store_t store;
    config_init(&store, buf, sizeof(buf));

    assert(config_set(&store, "a", "111", 3) == CONFIG_OK);
    assert(config_set(&store, "b", "222", 3) == CONFIG_OK);
    assert(config_set(&store, "c", "333", 3) == CONFIG_OK);

    size_t used_before = 256 - config_free_space(&store);

    assert(config_delete(&store, "b") == CONFIG_OK);
    assert(config_delete(&store, "nonexistent") == CONFIG_NOT_FOUND);

    /* "a" and "c" should still be accessible */
    char out[64];
    size_t out_len;
    assert(config_get(&store, "a", out, sizeof(out), &out_len) == CONFIG_OK);
    assert(memcmp(out, "111", 3) == 0);
    assert(config_get(&store, "c", out, sizeof(out), &out_len) == CONFIG_OK);
    assert(memcmp(out, "333", 3) == 0);

    /* "b" should be gone */
    assert(config_get(&store, "b", out, sizeof(out), &out_len) == CONFIG_NOT_FOUND);

    /* Free space should have increased */
    size_t used_after = 256 - config_free_space(&store);
    assert(used_after < used_before);

    printf(" PASSED\n");
}

static int iter_count;
static bool count_cb(const char *key, const void *value,
                     size_t val_len, void *user_data)
{
    (void)key; (void)value; (void)val_len; (void)user_data;
    iter_count++;
    return true;
}

static void test_config_iterate(void)
{
    printf("  test_config_iterate...");
    uint8_t buf[256];
    memset(buf, 0xFF, sizeof(buf));

    config_store_t store;
    config_init(&store, buf, sizeof(buf));

    config_set(&store, "x", "1", 1);
    config_set(&store, "y", "2", 1);
    config_set(&store, "z", "3", 1);

    iter_count = 0;
    config_iterate(&store, count_cb, NULL);
    assert(iter_count == 3);

    config_delete(&store, "y");
    iter_count = 0;
    config_iterate(&store, count_cb, NULL);
    assert(iter_count == 2);

    printf(" PASSED\n");
}

static void test_config_no_space(void)
{
    printf("  test_config_no_space...");
    uint8_t buf[16];  /* tiny buffer */
    memset(buf, 0xFF, sizeof(buf));

    config_store_t store;
    config_init(&store, buf, sizeof(buf));

    /* entry: 1 + 3("key") + 2 + 3("val") = 9 bytes */
    assert(config_set(&store, "key", "val", 3) == CONFIG_OK);
    assert(config_free_space(&store) == 7);

    /* Another 9-byte entry won't fit in remaining 7 bytes */
    assert(config_set(&store, "ke2", "val", 3) == CONFIG_NO_SPACE);

    printf(" PASSED\n");
}

static void test_config_bad_param(void)
{
    printf("  test_config_bad_param...");
    uint8_t buf[256];
    memset(buf, 0xFF, sizeof(buf));

    config_store_t store;
    config_init(&store, buf, sizeof(buf));

    /* Empty key */
    assert(config_set(&store, "", "val", 3) == CONFIG_BAD_PARAM);

    printf(" PASSED\n");
}

static void test_config_reinit(void)
{
    printf("  test_config_reinit...");
    uint8_t buf[256];
    memset(buf, 0xFF, sizeof(buf));

    config_store_t store;
    config_init(&store, buf, sizeof(buf));
    config_set(&store, "persist", "data123", 7);

    /* Simulate power cycle: re-init from same buffer */
    config_store_t store2;
    config_init(&store2, buf, sizeof(buf));

    char out[64];
    size_t out_len;
    assert(config_get(&store2, "persist", out, sizeof(out), &out_len) == CONFIG_OK);
    assert(out_len == 7);
    assert(memcmp(out, "data123", 7) == 0);

    printf(" PASSED\n");
}


/* ====================================================================
 * MAIN
 * ==================================================================== */

int main(void)
{
    printf("=== Exercise 1: Event Logger ===\n");
    test_logger_basic();
    test_logger_severity_filter();
    test_logger_overwrite();
    test_logger_query_limit();

    printf("\n=== Exercise 2: Command Dispatcher ===\n");
    test_cmd_register_and_find();
    test_cmd_dispatch_basic();
    test_cmd_dispatch_args();
    test_cmd_table_full();
    test_cmd_empty_line();

    printf("\n=== Exercise 3: Config Store ===\n");
    test_config_basic();
    test_config_overwrite();
    test_config_delete();
    test_config_iterate();
    test_config_no_space();
    test_config_bad_param();
    test_config_reinit();

    printf("\n*** All system design coding tests passed! ***\n");
    return 0;
}
