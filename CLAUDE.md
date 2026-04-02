# C Interview Prep - Android BSP / Firmware Engineer

## Project Purpose
Interview preparation for Android BSP and firmware engineer roles, with C coding as the primary focus.

## Project Structure (52 files)

### 01_c_fundamentals/ — Hands-on C exercises (TODO stubs + tests)
- `bit_manipulation/` — set/clear/toggle bits, Hamming weight, reverse bits, power of 2, XOR tricks
- `pointers/` — pointer arithmetic, function pointers, double pointers, string_split
- `memory/` — fixed-size block pool allocator, struct alignment/packing/sizeof/offsetof, keyword quiz (volatile/const/static/extern)
- `data_structures/` — linked list (reverse, cycle, merge, palindrome), ring buffer (power-of-2), hash table (chaining, resize, djb2)
- `strings/` — reimplement strlen/strcpy/strcmp/strstr/strlcpy, reverse words, atoi with overflow, itoa multi-base, anagram, RLE compress
- `preprocessor/` — MAX/MIN pitfalls, ARRAY_SIZE, container_of, X-macros (enum-to-string), STATIC_ASSERT, stringify/token paste, bit field macros, variadic macros

### 02_embedded_c/ — Embedded patterns (TODO stubs + tests)
- `ring_buffer/` — UART ISR-safe buffer with volatile, single-producer/single-consumer
- `state_machine/` — protocol frame parser (start byte, length, payload, XOR checksum)
- `register_access/` — MMIO macros (REG_READ/WRITE/SET_BITS/CLR_BITS), GPIO + Timer peripheral simulation
- `endianness/` — byte swap, network byte order, portable read/write, packet header parse/serialize
- `concurrency/` — thread-safe bounded queue (mutex + condvar, producer-consumer), reader-writer lock from scratch (writer starvation prevention)

### 03_linux_drivers/ — Kernel driver study material (code review, not buildable without kernel headers)
- `char_device/simple_chardev.c` — complete chardev: file_operations, ioctl, copy_to/from_user, mutex, goto-cleanup init
- `char_device/test_chardev_userspace.c` — userspace test program (buildable: `make test_chardev`)
- `char_device/kernel_api_cheatsheet.c` — memory (kmalloc/GFP), locking (mutex/spinlock/atomic), work deferral (workqueue/tasklet/timer), wait queues, kernel list_head, printing
- `platform_driver/i2c_sensor_driver.c` — I2C driver with regmap, sysfs, suspend/resume, DT matching
- `platform_driver/gpio_platform_driver.c` — platform driver with ioremap, threaded IRQ, DT resource parsing
- `device_tree/device_tree_guide.dts` — full DTS: CPU, UART, GPIO, I2C bus + children, SPI + flash partitions, clocks, pinctrl, regulators, LEDs, overlay example

### 04_android_bsp/ — Android BSP study material
- `hal/sensor_hal_example.c` — Legacy HAL (hw_module_t) + HIDL/AIDL patterns, Treble, VINTF
- `bootloader/boot_sequence.c` — 6-stage boot: BootROM → SPL → Bootloader → Kernel → Init → Zygote → SystemServer
- `system_design/system_design_questions.c` — 5 design scenarios: OTA update, sensor pipeline, board bringup, display pipeline, watchdog/reliability
- `system_design/sys_design_coding.{h,c}` + `test_sys_design.c` — 3 coding exercises: event logger, command dispatcher, config store (NVS)

## Build System
```bash
make all          # Build all 14 test binaries
make run          # Build and run all tests
make test_bit_ops # Build one exercise
make clean        # Remove binaries
```

### All 15 test targets:
test_bit_ops, test_pointers, test_mempool, test_struct, test_strings, test_preproc,
test_list, test_ringbuf, test_ht, test_uart, test_sm, test_endian, test_tsq, test_rwlock,
test_sysdesign

## Exercise Pattern
Each exercise follows: `header.h` (API + hints) → `impl.c` (TODO stubs) → `test_*.c` (assert-based tests).
Fill in function bodies in the `.c` files, then compile and run to verify.

## Suggested Practice Order
1. bit_ops → 2. pointers → 3. linked_list → 4. ring_buffer → 5. strings →
6. memory_pool → 7. hash_table → 8. preprocessor → 9. struct_alignment →
10. endianness → 11. state_machine → 12. uart_ring_buffer →
13. thread_safe_queue → 14. rwlock

Then review 03_linux_drivers/ and 04_android_bsp/ for conceptual prep.

## Notes
- 03/ and 04/ are study-only (require kernel headers or AOSP to build)
- Concurrency exercises (test_tsq, test_rwlock) use pthreads (`-pthread` flag)
- Preprocessor exercises compile with `-DDEBUG` flag
