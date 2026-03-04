/**
 * Struct Packing, Alignment & C Keywords - Interview Practice
 *
 * These questions test deep understanding of how C works at the memory level.
 * Very common in embedded/firmware interviews.
 *
 * This file contains questions to analyze AND code to implement.
 */
#ifndef STRUCT_ALIGNMENT_H
#define STRUCT_ALIGNMENT_H

#include <stdint.h>
#include <stddef.h>

/* ====================================================================
 * PART 1: sizeof and struct padding
 * ====================================================================
 *
 * Rules (on typical 32/64-bit systems):
 * - Each member is aligned to its own size (or max alignment of the struct)
 * - Struct total size is padded to a multiple of its largest member alignment
 * - char: 1-byte aligned, short: 2-byte aligned, int: 4-byte aligned
 * - Pointer: 4-byte (32-bit) or 8-byte (64-bit) aligned
 *
 * TODO: For each struct, predict sizeof() and verify with the test.
 *       Write your prediction as a comment next to each struct.
 */

struct A {
    char  c;     /* 1 byte */
    int   i;     /* 4 bytes */
    char  d;     /* 1 byte */
};
/* Predicted sizeof(struct A) on 64-bit = ??? (TODO: fill in) */

struct B {
    char  c;     /* 1 byte */
    char  d;     /* 1 byte */
    int   i;     /* 4 bytes */
};
/* Predicted sizeof(struct B) on 64-bit = ??? (TODO: fill in) */

struct C {
    char   c;    /* 1 byte */
    double d;    /* 8 bytes */
    int    i;    /* 4 bytes */
};
/* Predicted sizeof(struct C) on 64-bit = ??? (TODO: fill in) */

struct D {
    char   c;    /* 1 byte */
    int    i;    /* 4 bytes */
    double d;    /* 8 bytes */
};
/* Predicted sizeof(struct D) on 64-bit = ??? (TODO: fill in) */

/* Packed struct - no padding */
struct __attribute__((packed)) E {
    char  c;     /* 1 byte */
    int   i;     /* 4 bytes */
    char  d;     /* 1 byte */
};
/* Predicted sizeof(struct E) = ??? (TODO: fill in) */

/* ====================================================================
 * PART 2: offsetof
 * ====================================================================
 *
 * TODO: Implement your own version of offsetof.
 * The standard offsetof(type, member) returns the byte offset of a member.
 */
#define MY_OFFSETOF(type, member)  /* TODO: ((size_t)&((type *)0)->member) */

/* ====================================================================
 * PART 3: Bit Fields
 * ====================================================================
 *
 * Used in hardware register definitions.
 * Q: How are bit fields laid out in memory?
 * Q: Are bit fields portable across compilers and architectures?
 * A: No! Bit field layout is implementation-defined. Use manual
 *    bit masks for portable code.
 */

struct gpio_reg {
    uint32_t pin0_mode  : 2;  /* Bits 0-1 */
    uint32_t pin1_mode  : 2;  /* Bits 2-3 */
    uint32_t pin2_mode  : 2;  /* Bits 4-5 */
    uint32_t pin3_mode  : 2;  /* Bits 6-7 */
    uint32_t reserved   : 24; /* Bits 8-31 */
};

/* ====================================================================
 * PART 4: volatile, const, static, extern - Keyword Quiz
 * ====================================================================
 *
 * TODO: For each declaration, explain what it means in comments.
 * Then verify your understanding with the test.
 */

/* Q1: What does volatile mean? When must you use it?
 * TODO: Write your answer here */

/* Q2: Explain each declaration: */
/* const int *p;           -- TODO: what does this mean? */
/* int *const p;           -- TODO: what does this mean? */
/* const int *const p;     -- TODO: what does this mean? */
/* volatile const int *p;  -- TODO: what does this mean? */

/* Q3: What does static mean in each context? */
/* static int x;              -- at file scope: TODO */
/* static int x;              -- inside a function: TODO */
/* static void foo(void);     -- at file scope: TODO */

/* Q4: What does extern mean? */
/* extern int x;           -- TODO */

/* ====================================================================
 * PART 5: Practical exercises
 * ==================================================================== */

/*
 * Given a struct type and a pointer to one of its members,
 * return a pointer to the containing struct.
 * (This is container_of, but implement it here as a function for testing.)
 */
struct example_device {
    int    id;
    char   name[16];
    int    status;
    void  *private_data;
};

/* Return the offset of the 'status' field in example_device */
size_t get_status_offset(void);

/* Given a pointer to the 'status' field, return pointer to the device */
struct example_device *device_from_status(int *status_ptr);

/*
 * Reorder struct members to minimize padding.
 * TODO: Define an optimized version of struct C above with minimum sizeof.
 */
struct C_optimized {
    /* TODO: reorder members of struct C to minimize size */
    char   c;
    int    i;
    double d;
};

#endif /* STRUCT_ALIGNMENT_H */
