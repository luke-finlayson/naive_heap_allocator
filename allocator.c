/**
 * Basic "malloc" & "free" example that manages allocations from a static heap.
 */
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "allocator.h"


typedef struct block_header_t
{
    /* Flag for signaling if the following block is free for re-allocating */
    bool is_free;

    /* The length (in octets) of the following block */
    size_t length;

} block_header_t;


/* Pre-allocated array of memory. */
static uint8_t heap[MAX_HEAP_SIZE];

/* Pointer to the element after the end of the allocated heap memory  */
static size_t heap_ptr = 0;


void *
allocator_malloc(size_t size)
{
    size_t i;
    block_header_t *block_header;

    /* Return NULL if a non-sensical size was requested */
    if (size == 0) return NULL;

    for (i = 0; i < MAX_HEAP_SIZE;)
    {
        /**
         * Assume that our heap is valid, and get a reference to the current
         * block header
         */
        block_header = (block_header_t *)(heap + i);

        /* Reached end of allocated heap */
        if (i == heap_ptr)
        {
            /* Return NULL if heap is full */
            if (size > MAX_HEAP_SIZE - sizeof(*block_header) - i)
                return NULL;

            /**
             * Otherwise, increase the size of the heap
             * and initialise the new block
             */
            block_header->is_free = false;
            block_header->length = size;

            i += sizeof(*block_header);
            heap_ptr = i + size;

            return (void *)(heap + i);
        }

        /**
         * Move the current index past the block header so it points to the
         * actual block data
         */
        i += sizeof(*block_header);

        /* Allocate here, if the current block is free and has space */
        if (block_header->is_free && size <= block_header->length)
        {
            block_header->is_free = false;
            return (void *)(heap + i);
        }

        /* Current block is not free, so skip past it */
        i += block_header->length;
        continue;
    }

    return NULL;
}


void
allocator_free(void *p)
{
    size_t i;
    block_header_t *block_header;

    /* Early exit if given an invalid pointer */
    if (p == NULL) return;
    if (p >= (void *)(heap + heap_ptr)) return;

    for (i = 0; i < MAX_HEAP_SIZE;)
    {
        /* and another exit in case we've overshot the target pointer */
        if (p < (void *)(heap + i)) return;

        /* or if we are about to overshoot the allocated section of the heap */
        if (i + sizeof(*block_header) > heap_ptr) return;

        /**
         * Assume that our heap is valid, and get a reference to the current
         * block header
         */
        block_header = (block_header_t *)(heap + i);
        i += sizeof(*block_header);

        /**
         * Free the block if (and only if) the given pointer points to the
         * start of the current block data
         */
        if (p == (void *)(heap + i))
        {
            block_header->is_free = true;
            return;
        }

        i += block_header->length;
    }
}
