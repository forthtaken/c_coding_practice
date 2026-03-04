/**
 * Preprocessor Tricks - Interview Practice
 *
 * The C preprocessor is heavily used in kernel code, driver development,
 * and firmware. Interviewers love asking about macro pitfalls and tricks.
 *
 * This file IS the exercise — read each section, understand the pattern,
 * and fill in the TODOs. The test file verifies correctness.
 */
#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <stddef.h>
#include <stdint.h>

/* ====================================================================
 * 1. BASIC MACRO PITFALLS
 * ====================================================================
 *
 * Q: Why do we parenthesize macro arguments and the entire expression?
 * Q: What's wrong with #define SQUARE(x) x * x?
 *    Answer: SQUARE(1+2) expands to 1+2 * 1+2 = 1+4+2 = 7, not 9
 */

/* TODO: Define a safe MAX macro that evaluates each argument only once.
 * Hint: Use GCC statement expression ({ ... }) to avoid double evaluation.
 * For portability, also provide a simple version. */
#define MAX_SIMPLE(a, b)  /* TODO: Simple but evaluates args twice */

/* GCC extension: evaluate-once version using typeof */
#define MAX_SAFE(a, b)    /* TODO: Use ({ typeof(a) _a = (a); ... }) */

/* TODO: Define MIN similarly */
#define MIN_SIMPLE(a, b)  /* TODO */

/* TODO: Clamp a value between lo and hi */
#define CLAMP(val, lo, hi)  /* TODO */

/* ====================================================================
 * 2. ARRAY_SIZE - Know this cold
 * ==================================================================== */

/* TODO: Return the number of elements in a statically-allocated array.
 * This should NOT work on pointers (only on real arrays). */
#define ARRAY_SIZE(arr)  /* TODO: sizeof(arr) / sizeof((arr)[0]) */

/* ====================================================================
 * 3. CONTAINER_OF - Used extensively in Linux kernel
 * ====================================================================
 *
 * Given a pointer to a member of a struct, get a pointer to the
 * containing struct.
 *
 * Example:
 *   struct device { int id; struct list_head list; };
 *   // Given &dev->list, get back &dev
 *   struct device *dev = container_of(list_ptr, struct device, list);
 */

/* TODO: Implement container_of.
 * Hint: Use offsetof(type, member) to find the byte offset,
 * then subtract it from the member pointer. */
#define container_of(ptr, type, member)  /* TODO */

/* ====================================================================
 * 4. BIT FIELD MACROS - Common in register definitions
 * ==================================================================== */

#define BIT(n)                  (1U << (n))
#define BITS_MASK(hi, lo)       /* TODO: Create mask from bit hi down to lo */
#define GET_FIELD(val, hi, lo)  /* TODO: Extract bits [hi:lo] from val */
#define SET_FIELD(val, hi, lo, field_val)  /* TODO: Set bits [hi:lo] to field_val */

/* ====================================================================
 * 5. DO-WHILE(0) PATTERN
 * ====================================================================
 *
 * Q: Why wrap multi-statement macros in do { ... } while(0)?
 * A: So they work correctly in all control flow contexts:
 *    if (cond) MY_MACRO(x); else ...
 *    Without do-while(0), the else binds to the wrong if.
 */

/* TODO: Define a multi-statement macro using do-while(0) pattern.
 * This macro should: set *ptr = val, then increment a counter. */
extern int macro_counter;
#define SET_AND_COUNT(ptr, val)  /* TODO: do { *(ptr) = (val); macro_counter++; } while(0) */

/* ====================================================================
 * 6. STRINGIFY AND TOKEN PASTING
 * ==================================================================== */

/* Stringify: convert macro argument to a string literal */
#define STRINGIFY(x)   #x
#define XSTRINGIFY(x)  STRINGIFY(x)  /* Expands x first, then stringifies */

/* Token pasting: concatenate tokens */
#define CONCAT(a, b)   a ## b
#define XCONCAT(a, b)  CONCAT(a, b)

/* TODO: Define a macro that creates a unique variable name using __LINE__
 * e.g., UNIQUE_VAR(temp) on line 100 -> temp_100 */
#define UNIQUE_VAR(prefix)  /* TODO: Use XCONCAT */

/* ====================================================================
 * 7. X-MACRO PATTERN - Powerful code generation technique
 * ====================================================================
 *
 * X-macros define a list once and expand it in multiple ways.
 * Used in: error code tables, enum-to-string, register maps, command tables.
 */

/* Define the list of error codes once */
#define ERROR_LIST(X) \
    X(ERR_NONE,      0, "No error")       \
    X(ERR_TIMEOUT,   1, "Timeout")         \
    X(ERR_OVERFLOW,  2, "Buffer overflow") \
    X(ERR_INVALID,   3, "Invalid input")   \
    X(ERR_HARDWARE,  4, "Hardware fault")

/* Generate the enum */
typedef enum {
#define X_ENUM(name, val, str) name = val,
    ERROR_LIST(X_ENUM)
#undef X_ENUM
} error_code_t;

/* TODO: Implement this function using the X-macro pattern.
 * It should return the string for a given error code.
 * Hint: Use a switch-case generated by the X-macro. */
const char *error_to_string(error_code_t code);

/* TODO: Implement this function using X-macro.
 * Return the error code for a given string name, or -1 if not found. */
int error_from_string(const char *name);

/* ====================================================================
 * 8. STATIC_ASSERT (compile-time assertion)
 * ==================================================================== */

/* TODO: Implement a compile-time assertion macro.
 * If the condition is false, it should cause a compilation error.
 * Hint: Use a negative-sized array trick or _Static_assert in C11. */
#define STATIC_ASSERT(cond, msg)  /* TODO */

/* ====================================================================
 * 9. LIKELY/UNLIKELY - Branch prediction hints (Linux kernel)
 * ==================================================================== */

#ifdef __GNUC__
#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#else
#define likely(x)   (x)
#define unlikely(x) (x)
#endif

/* ====================================================================
 * 10. COMPILE-TIME TYPE CHECKING IN MACROS
 * ==================================================================== */

/* TODO: Define a macro that swaps two variables of the SAME type.
 * Use typeof (GCC extension) to ensure type safety. */
#define SWAP(a, b)  /* TODO: typeof(a) _tmp = (a); (a) = (b); (b) = _tmp; */

/* ====================================================================
 * 11. VARIADIC MACROS
 * ==================================================================== */

/* Debug print that includes file and line */
#define DEBUG_PRINT(fmt, ...) \
    printf("[%s:%d] " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)

/* TODO: Conditional debug print (only when DEBUG is defined) */
#ifdef DEBUG
#define DBG(fmt, ...)  /* TODO: call DEBUG_PRINT */
#else
#define DBG(fmt, ...)  /* TODO: do nothing, but consume args */
#endif

#endif /* PREPROCESSOR_H */
