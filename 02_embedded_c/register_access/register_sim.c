/**
 * Hardware Register Access - Implementation
 *
 * TODO: Implement the register access macros and peripheral APIs.
 *
 * For testing purposes, we simulate hardware registers using arrays.
 * In real embedded code, the base_addr would be the actual peripheral address
 * (e.g., 0x40020000 for GPIOA on STM32).
 *
 * Compile: gcc -Wall -Wextra -o test_regs register_sim.c test_register_sim.c
 */
#include "register_sim.h"

/* ---- Simulated register memory (for testing on host) ---- */
/* In real hardware, this would be actual memory-mapped registers */
static volatile uint32_t sim_gpio_regs[5] = {0};  /* DATA, DIR, SET, CLR, TOGGLE */
static volatile uint32_t sim_timer_regs[4] = {0};  /* CTRL, COUNT, RELOAD, STATUS */

/* Base addresses for simulation */
const uintptr_t GPIO_SIM_BASE  = (uintptr_t)sim_gpio_regs;
const uintptr_t TIMER_SIM_BASE = (uintptr_t)sim_timer_regs;

/* ---- GPIO Implementation ---- */

void gpio_init(gpio_dev_t *dev, uintptr_t base)
{
    /* TODO: Store base address, clear all registers */
    (void)dev; (void)base;
}

void gpio_set_direction(gpio_dev_t *dev, int pin, int output)
{
    /*
     * TODO: Set or clear the bit for `pin` in the direction register.
     * output=1 means output, output=0 means input.
     * Use REG_SET_BITS or REG_CLR_BITS.
     */
    (void)dev; (void)pin; (void)output;
}

void gpio_write_pin(gpio_dev_t *dev, int pin, int value)
{
    /*
     * TODO: Write a pin high or low.
     * Use the SET or CLR register (not read-modify-write on DATA).
     * This is the preferred method on real hardware because it's atomic.
     */
    (void)dev; (void)pin; (void)value;
}

int gpio_read_pin(gpio_dev_t *dev, int pin)
{
    /* TODO: Read and return the pin value (0 or 1) */
    (void)dev; (void)pin;
    return 0;
}

void gpio_toggle_pin(gpio_dev_t *dev, int pin)
{
    /* TODO: Use the TOGGLE register */
    (void)dev; (void)pin;
}

/* ---- Timer Implementation ---- */

void timer_init(timer_dev_t *dev, uintptr_t base)
{
    /* TODO */
    (void)dev; (void)base;
}

void timer_set_reload(timer_dev_t *dev, uint32_t reload_val)
{
    /* TODO */
    (void)dev; (void)reload_val;
}

void timer_set_prescaler(timer_dev_t *dev, uint8_t prescaler)
{
    /*
     * TODO: Write prescaler value into the PRESCALE field of CTRL register.
     * Must not disturb other bits in the control register.
     * Use REG_WRITE_FIELD macro.
     */
    (void)dev; (void)prescaler;
}

void timer_enable(timer_dev_t *dev, int enable)
{
    /* TODO: Set or clear TIMER_CTRL_ENABLE bit */
    (void)dev; (void)enable;
}

int timer_has_overflowed(timer_dev_t *dev)
{
    /* TODO: Check TIMER_STATUS_OVERFLOW bit */
    (void)dev;
    return 0;
}

void timer_clear_overflow(timer_dev_t *dev)
{
    /*
     * TODO: Clear the overflow flag.
     * Status register is W1C (Write-1-to-Clear):
     * Write a 1 to the bit position to clear it.
     */
    (void)dev;
}
