#pragma once

#include <stdlib.h>

#define MAX_HEAP_SIZE           (1000000)


extern void *
allocator_malloc(size_t size);


extern void
allocator_free(void *p);
