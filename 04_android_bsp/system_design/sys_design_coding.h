/**
 * System Design Coding Exercises - Android BSP / Firmware
 *
 * These are coding exercises for common system integration patterns.
 * Unlike the conceptual questions in system_design_questions.c,
 * these require actual implementation.
 *
 * Exercise 1: Event Logger     - circular log buffer with severity filtering
 * Exercise 2: Command Dispatch - table-driven command handler (debug console)
 * Exercise 3: Config Store     - key-value store in a flat byte buffer (NVS)
 */
#ifndef SYS_DESIGN_CODING_H
#define SYS_DESIGN_CODING_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* ====================================================================
 * EXERCISE 1: EVENT LOGGER
 * ====================================================================
 *
 * Scenario: Firmware needs a fixed-size circular log buffer that stores
 * timestamped events. When the buffer is full, oldest entries are
 * overwritten. An external tool can query logs by severity level.
 *
 * This pattern appears in:
 *   - Android's liblog / kernel printk ring buffer
 *   - Firmware crash/debug logs stored in persistent RAM (pstore)
 *   - Bootloader logging before filesystem is available
 *
 * Hints:
 *   - Use a circular array of log_entry_t
 *   - Track head (next write position) and count
 *   - When count == capacity, overwrite oldest (advance head)
 *   - log_query iterates from oldest to newest, filtering by min_severity
 */

#define LOG_MAX_MSG 64

typedef enum {
    LOG_DEBUG = 0,
    LOG_INFO  = 1,
    LOG_WARN  = 2,
    LOG_ERROR = 3,
    LOG_LEVEL_COUNT
} log_level_t;

typedef struct {
    uint32_t    timestamp;              /* monotonic tick count */
    log_level_t level;
    char        message[LOG_MAX_MSG];   /* null-terminated */
} log_entry_t;

typedef struct {
    log_entry_t *entries;   /* allocated array of 'capacity' entries */
    size_t       capacity;
    size_t       head;      /* index of next write slot */
    size_t       count;     /* number of valid entries (up to capacity) */
} event_logger_t;

/* Initialize logger with given capacity. Returns false on alloc failure. */
bool logger_init(event_logger_t *log, size_t capacity);

/* Free logger resources. */
void logger_destroy(event_logger_t *log);

/* Append a log entry. Overwrites oldest if full. */
void logger_write(event_logger_t *log, uint32_t timestamp,
                  log_level_t level, const char *message);

/*
 * Query entries with level >= min_level.
 * Copies matching entries into out_buf (up to out_max entries).
 * Returns number of entries copied.
 * Entries should be returned oldest-first.
 */
size_t logger_query(const event_logger_t *log, log_level_t min_level,
                    log_entry_t *out_buf, size_t out_max);

/* Return total number of entries currently stored. */
size_t logger_count(const event_logger_t *log);


/* ====================================================================
 * EXERCISE 2: COMMAND DISPATCHER
 * ====================================================================
 *
 * Scenario: A debug UART console on a dev board accepts text commands.
 * You need a registration-based command dispatcher: modules register
 * their commands at startup, then the dispatcher looks up and executes
 * the right handler when a command string arrives.
 *
 * This pattern appears in:
 *   - U-Boot shell commands
 *   - Android's adb shell / vendor debug daemons
 *   - RTOS CLI frameworks (FreeRTOS+CLI, Zephyr shell)
 *
 * Hints:
 *   - Store commands in a fixed-size table (no malloc)
 *   - cmd_dispatch should parse "name arg1 arg2" -> find handler -> call it
 *   - Handler receives (argc, argv) like main()
 *   - Return CMD_NOT_FOUND if command doesn't exist
 */

#define CMD_MAX_COMMANDS 16
#define CMD_MAX_ARGS     8
#define CMD_NAME_MAX     16

typedef int (*cmd_handler_t)(int argc, const char *argv[]);

typedef struct {
    char          name[CMD_NAME_MAX];
    const char   *help;         /* short help string (not owned) */
    cmd_handler_t handler;
} cmd_entry_t;

typedef struct {
    cmd_entry_t commands[CMD_MAX_COMMANDS];
    size_t      count;
} cmd_table_t;

typedef enum {
    CMD_OK        =  0,
    CMD_ERROR     = -1,
    CMD_NOT_FOUND = -2,
    CMD_TABLE_FULL= -3,
} cmd_result_t;

/* Initialize command table. */
void cmd_init(cmd_table_t *tbl);

/* Register a command. Returns CMD_TABLE_FULL if table is full. */
cmd_result_t cmd_register(cmd_table_t *tbl, const char *name,
                          const char *help, cmd_handler_t handler);

/*
 * Dispatch a command line string (e.g. "gpio set 5 1").
 * Parses into tokens, looks up handler by first token, calls it.
 * Returns the handler's return value, or CMD_NOT_FOUND.
 *
 * NOTE: 'line' will be modified in-place (tokenized with \0).
 */
cmd_result_t cmd_dispatch(cmd_table_t *tbl, char *line);

/* Find a command entry by name. Returns NULL if not found. */
const cmd_entry_t *cmd_find(const cmd_table_t *tbl, const char *name);


/* ====================================================================
 * EXERCISE 3: CONFIG STORE (Key-Value in Flat Buffer)
 * ====================================================================
 *
 * Scenario: A device needs to persist configuration in a fixed-size
 * flash region (no filesystem). Implement a simple key-value store
 * over a flat byte buffer. Keys are short strings, values are blobs.
 *
 * This pattern appears in:
 *   - ESP-IDF NVS (Non-Volatile Storage)
 *   - Android persistent properties (/data/property/persistent_properties)
 *   - Bootloader environment variables (U-Boot env)
 *
 * Storage layout (packed, no alignment padding):
 *   [key_len:1][key:key_len][val_len:2 LE][value:val_len] ...
 *   Unused space is filled with 0xFF (erased flash).
 *
 * Hints:
 *   - config_set: if key exists, delete old entry first, then append
 *   - config_delete: compact remaining entries to fill the gap
 *   - config_get: linear scan through entries
 *   - Check for sufficient free space before writing
 */

#define CONFIG_KEY_MAX  32
#define CONFIG_VAL_MAX  256

typedef struct {
    uint8_t *buf;       /* backing buffer (simulates flash region) */
    size_t   buf_size;  /* total buffer size */
    size_t   used;      /* bytes used by entries */
} config_store_t;

typedef enum {
    CONFIG_OK       =  0,
    CONFIG_NOT_FOUND= -1,
    CONFIG_NO_SPACE = -2,
    CONFIG_BAD_PARAM= -3,
} config_result_t;

/*
 * Initialize store over a buffer.
 * If the buffer is all 0xFF, it's treated as empty.
 * Otherwise, scan to compute 'used' from existing entries.
 */
void config_init(config_store_t *store, uint8_t *buf, size_t buf_size);

/*
 * Get value for key. Copies value into out_val (up to out_max bytes).
 * Sets *out_len to actual value length.
 * Returns CONFIG_NOT_FOUND if key doesn't exist.
 */
config_result_t config_get(const config_store_t *store, const char *key,
                           void *out_val, size_t out_max, size_t *out_len);

/*
 * Set key=value. If key already exists, it is replaced.
 * Returns CONFIG_NO_SPACE if the buffer is full.
 * Returns CONFIG_BAD_PARAM if key_len==0, key_len>CONFIG_KEY_MAX,
 *   or val_len>CONFIG_VAL_MAX.
 */
config_result_t config_set(config_store_t *store, const char *key,
                           const void *value, size_t val_len);

/*
 * Delete a key. Compacts remaining entries.
 * Returns CONFIG_NOT_FOUND if key doesn't exist.
 */
config_result_t config_delete(config_store_t *store, const char *key);

/*
 * Iterate over all entries. Callback receives key, value, val_len.
 * Return false from callback to stop iteration.
 */
typedef bool (*config_iter_cb)(const char *key, const void *value,
                               size_t val_len, void *user_data);
void config_iterate(const config_store_t *store, config_iter_cb cb,
                    void *user_data);

/* Return number of bytes free in the store. */
size_t config_free_space(const config_store_t *store);

#endif /* SYS_DESIGN_CODING_H */
