CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
LDFLAGS_PTHREAD = -pthread

# ---- Bit Manipulation ----
BIT_DIR = 01_c_fundamentals/bit_manipulation
test_bit_ops: $(BIT_DIR)/bit_ops.c $(BIT_DIR)/test_bit_ops.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Pointers ----
PTR_DIR = 01_c_fundamentals/pointers
test_pointers: $(PTR_DIR)/pointers.c $(PTR_DIR)/test_pointers.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Memory Pool ----
MEM_DIR = 01_c_fundamentals/memory
test_mempool: $(MEM_DIR)/memory_pool.c $(MEM_DIR)/test_memory_pool.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Struct Alignment ----
test_struct: $(MEM_DIR)/struct_alignment.c $(MEM_DIR)/test_struct_alignment.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Strings ----
STR_DIR = 01_c_fundamentals/strings
test_strings: $(STR_DIR)/strings.c $(STR_DIR)/test_strings.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Preprocessor ----
PREP_DIR = 01_c_fundamentals/preprocessor
test_preproc: $(PREP_DIR)/preprocessor.c $(PREP_DIR)/test_preprocessor.c
	$(CC) $(CFLAGS) -DDEBUG -o $@ $^

# ---- Linked List ----
DS_DIR = 01_c_fundamentals/data_structures
test_list: $(DS_DIR)/linked_list.c $(DS_DIR)/test_linked_list.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Ring Buffer ----
test_ringbuf: $(DS_DIR)/ring_buffer.c $(DS_DIR)/test_ring_buffer.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Hash Table ----
test_ht: $(DS_DIR)/hashtable.c $(DS_DIR)/test_hashtable.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- UART Ring Buffer (Embedded) ----
EMB_RING_DIR = 02_embedded_c/ring_buffer
test_uart: $(EMB_RING_DIR)/uart_ring_buffer.c $(EMB_RING_DIR)/test_uart_ring_buffer.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- State Machine ----
SM_DIR = 02_embedded_c/state_machine
test_sm: $(SM_DIR)/state_machine.c $(SM_DIR)/test_state_machine.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Endianness ----
END_DIR = 02_embedded_c/endianness
test_endian: $(END_DIR)/endian.c $(END_DIR)/test_endian.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Thread-Safe Queue (pthreads) ----
CONC_DIR = 02_embedded_c/concurrency
test_tsq: $(CONC_DIR)/thread_safe_queue.c $(CONC_DIR)/test_thread_safe_queue.c
	$(CC) $(CFLAGS) $(LDFLAGS_PTHREAD) -o $@ $^

# ---- Reader-Writer Lock (pthreads) ----
test_rwlock: $(CONC_DIR)/rwlock.c $(CONC_DIR)/test_rwlock.c
	$(CC) $(CFLAGS) $(LDFLAGS_PTHREAD) -o $@ $^

# ---- System Design Coding ----
SYSDES_DIR = 04_android_bsp/system_design
test_sysdesign: $(SYSDES_DIR)/sys_design_coding.c $(SYSDES_DIR)/test_sys_design.c
	$(CC) $(CFLAGS) -o $@ $^

# ---- Aggregate targets ----
ALL_TESTS = test_bit_ops test_pointers test_mempool test_struct \
            test_strings test_preproc \
            test_list test_ringbuf test_ht \
            test_uart test_sm test_endian \
            test_tsq test_rwlock test_sysdesign

all: $(ALL_TESTS)

run: all
	@echo "\n=========================================="
	@echo "  Running all tests..."
	@echo "==========================================\n"
	@for t in $(ALL_TESTS); do \
		echo "--- $$t ---"; \
		./$$t || true; \
		echo ""; \
	done

clean:
	rm -f $(ALL_TESTS)

# ---- Userspace chardev test (requires kernel module loaded) ----
CHARDEV_DIR = 03_linux_drivers/char_device
test_chardev: $(CHARDEV_DIR)/test_chardev_userspace.c
	$(CC) $(CFLAGS) -o $@ $^

# NOTE: 03_linux_drivers/ kernel modules require kernel headers and are
#       meant for code review/study. Build with kernel's Kbuild system.
# NOTE: 04_android_bsp/ files are reference material for interview prep.
#       They require the Android build system (AOSP) and are study-only.

.PHONY: all run clean
