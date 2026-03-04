/**
 * Hardware Register Access Simulation
 *
 * Practice memory-mapped I/O patterns used in embedded development.
 * This simulates a simple GPIO and timer peripheral.
 *
 * Common interview questions:
 * - "How do you read/write a hardware register in C?"
 * - "What is volatile and why is it needed for MMIO?"
 * - "How do you set/clear specific bits in a register without affecting others?"
 */
#ifndef REGISTER_SIM_H
#define REGISTER_SIM_H

#include <stdint.h>

/* ---- Simulated GPIO Peripheral ---- */

/* Register offsets (relative to base address) */
#define GPIO_DATA_REG     0x00  /* R/W: Pin data */
#define GPIO_DIR_REG      0x04  /* R/W: Direction (1=output, 0=input) */
#define GPIO_SET_REG      0x08  /* W:   Set bits (write 1 to set) */
#define GPIO_CLR_REG      0x0C  /* W:   Clear bits (write 1 to clear) */
#define GPIO_TOGGLE_REG   0x10  /* W:   Toggle bits (write 1 to toggle) */

/* Number of GPIO pins */
#define GPIO_NUM_PINS     32

/* ---- Simulated Timer Peripheral ---- */

#define TIMER_CTRL_REG    0x00  /* R/W: Control register */
#define TIMER_COUNT_REG   0x04  /* R:   Current count value */
#define TIMER_RELOAD_REG  0x08  /* R/W: Reload value */
#define TIMER_STATUS_REG  0x0C  /* R/W1C: Status (write 1 to clear) */

/* Timer control register bits */
#define TIMER_CTRL_ENABLE     (1U << 0)
#define TIMER_CTRL_INT_EN     (1U << 1)
#define TIMER_CTRL_ONE_SHOT   (1U << 2)
#define TIMER_CTRL_PRESCALE_MASK  (0x7U << 4)
#define TIMER_CTRL_PRESCALE_SHIFT 4

/* Timer status bits */
#define TIMER_STATUS_OVERFLOW (1U << 0)

/* ---- Memory-Mapped I/O Macros ---- */

/*
 * TODO: Define these macros for register access.
 * They should cast the address to a volatile uint32_t pointer and dereference it.
 *
 * Example usage:
 *   REG_WRITE(GPIO_BASE + GPIO_DIR_REG, 0xFF);
 *   uint32_t val = REG_READ(GPIO_BASE + GPIO_DATA_REG);
 */
#define REG_WRITE(addr, val)  /* TODO */
#define REG_READ(addr)        /* TODO */

/* Modify specific bits: read-modify-write pattern */
#define REG_SET_BITS(addr, mask)    /* TODO: Set bits in mask without changing others */
#define REG_CLR_BITS(addr, mask)    /* TODO: Clear bits in mask without changing others */
#define REG_TOGGLE_BITS(addr, mask) /* TODO */

/* Write a field within a register (clear old value, set new) */
#define REG_WRITE_FIELD(addr, mask, shift, val) /* TODO */
#define REG_READ_FIELD(addr, mask, shift)       /* TODO */

/* ---- GPIO API ---- */

typedef struct {
    uintptr_t base_addr;
} gpio_dev_t;

void gpio_init(gpio_dev_t *dev, uintptr_t base);
void gpio_set_direction(gpio_dev_t *dev, int pin, int output);
void gpio_write_pin(gpio_dev_t *dev, int pin, int value);
int  gpio_read_pin(gpio_dev_t *dev, int pin);
void gpio_toggle_pin(gpio_dev_t *dev, int pin);

/* ---- Timer API ---- */

typedef struct {
    uintptr_t base_addr;
} timer_dev_t;

void timer_init(timer_dev_t *dev, uintptr_t base);
void timer_set_reload(timer_dev_t *dev, uint32_t reload_val);
void timer_set_prescaler(timer_dev_t *dev, uint8_t prescaler);
void timer_enable(timer_dev_t *dev, int enable);
int  timer_has_overflowed(timer_dev_t *dev);
void timer_clear_overflow(timer_dev_t *dev);

#endif /* REGISTER_SIM_H */
