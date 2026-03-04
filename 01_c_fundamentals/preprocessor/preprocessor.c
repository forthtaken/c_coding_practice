/**
 * Preprocessor - Implementation of functions that support macro exercises.
 *
 * Compile: gcc -Wall -Wextra -DDEBUG -o test_preproc preprocessor.c test_preprocessor.c
 */
#include <stdio.h>
#include <string.h>
#include "preprocessor.h"

/* Counter used by SET_AND_COUNT macro */
int macro_counter = 0;

const char *error_to_string(error_code_t code)
{
    /*
     * TODO: Use the X-macro pattern to generate a switch-case:
     *
     * switch (code) {
     * #define X_STR(name, val, str) case name: return str;
     *     ERROR_LIST(X_STR)
     * #undef X_STR
     *     default: return "Unknown error";
     * }
     */
    (void)code;
    return "Unknown error";
}

int error_from_string(const char *name)
{
    /*
     * TODO: Use the X-macro pattern to generate if-else comparisons:
     *
     * #define X_CMP(ename, val, str) if (strcmp(name, #ename) == 0) return val;
     *     ERROR_LIST(X_CMP)
     * #undef X_CMP
     *     return -1;
     */
    (void)name;
    return -1;
}
