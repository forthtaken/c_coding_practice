/**
 * Struct Alignment - Implementation
 *
 * Compile: gcc -Wall -Wextra -o test_struct struct_alignment.c test_struct_alignment.c
 */
#include "struct_alignment.h"
#include <stddef.h>

size_t get_status_offset(void)
{
    /* TODO: Use offsetof (or MY_OFFSETOF once implemented) */
    return 0;
}

struct example_device *device_from_status(int *status_ptr)
{
    /*
     * TODO: Use the offset of 'status' to compute the base pointer.
     * This is the container_of pattern:
     * return (struct example_device *)((char *)status_ptr - offsetof(struct example_device, status));
     */
    (void)status_ptr;
    return NULL;
}
