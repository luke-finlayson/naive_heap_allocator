/**
 * Basic "malloc" & "free" example that manages allocations from a static heap.
 */
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "allocator.h"

/** THe maximum size of the heap (in octets) */
#define HEAP_SIZE           (1000000)


typedef struct block_header_t
{
    /* The length (in octets) of the following block */
    size_t length;

    /* Pointer to the next free block */
    struct block_header_t *next;

} block_header_t;


/* Pre-allocated array of memory. */
static uint8_t heap[HEAP_SIZE];

/* Head of the list of free blocks */
static block_header_t free_head = {
    .length = 0,
    .next = NULL
};


/** @brief Returns a pointer to the next adjacent block header.
 *
 * @param header    The source block header.
 *
 * @returns         A pointer to the next block header.
 */
block_header_t *
next_of(block_header_t *header)
{
    return (block_header_t *)((uint8_t *)header + sizeof(*header) + header->length);
}


void
allocator_init(void)
{
    block_header_t *initial_block = (block_header_t *)heap;

    /*
     * We initialise the heap by creating a single initial block that fills
     * the entire space.
     *
     * Later on, when allocating, larger blocks will be split up into smaller
     * blocks as needed.
     */
    initial_block->length = HEAP_SIZE - sizeof(*initial_block);
    initial_block->next = NULL;

    free_head.next = initial_block;
}


void *
allocator_malloc(size_t size)
{
    block_header_t *prev_header = &free_head;
    block_header_t *current_header = free_head.next;

    if (size == 0) return NULL;

    /* Locate the first free block that will fit the data */
    while (current_header != NULL)
    {
        /* Skip past free blocks that are too small */
        if (current_header->length < size)
        {
            prev_header = current_header;
            current_header = current_header->next;

            continue;
        }

        /* Split up the target block if it will have enough space leftover */
        if (current_header->length - size > sizeof(*current_header))
        {
            block_header_t *new_block_header = (
                (block_header_t *)((uint8_t *)current_header
                + sizeof(*current_header)
                + size)
            );

            new_block_header->length = (
                current_header->length
                - sizeof(*new_block_header)
                - size
            );
            current_header->length = size;

            new_block_header->next = current_header->next;
            prev_header->next = new_block_header;
        }
        /* Otherwise just allocate the entire target block */
        else
        {
            prev_header->next = current_header->next;
        }

        current_header->next = NULL;
        return (void *)((uint8_t *)current_header + sizeof(*current_header));
    }

    return NULL;
}


void
allocator_free(void *p)
{
    block_header_t *prev_free_header;
    block_header_t *target_header;
    block_header_t *next_free_header;

    /* Ignore obviously invalid pointers */
    if (p == NULL) return;
    if (p < (void *)heap || p > (void*)((uint8_t *)heap + HEAP_SIZE)) return;

    /* Otherwise, assume the given pointer points to the start a valid block */
    target_header = (block_header_t *)((uint8_t *)p - sizeof(*target_header));

    /* Locate the nearest free neighbours */
    prev_free_header = &free_head;
    next_free_header = free_head.next;

    while (next_free_header != NULL && next_free_header < target_header)
    {
        /* Quit if the target block is already free */
        if (next_free_header == target_header) return;

        prev_free_header = next_free_header;
        next_free_header = next_free_header->next;
    }

    /* Merge with next block if they are adjacent */
    if (next_free_header == next_of(target_header))
    {
        target_header->length += sizeof(*next_free_header) + next_free_header->length;
        target_header->next = next_free_header->next;
    }
    else
    {
        target_header->next = next_free_header;
    }

    /* Merge with previous block if they are adjacent */
    if (prev_free_header != &free_head
        && next_of(prev_free_header) == target_header)
    {
        prev_free_header->length += sizeof(*target_header) * target_header->length;
        prev_free_header->next = target_header->next;
    }
    else
    {
        prev_free_header->next = target_header;
    }
}
