#pragma once

#include <stdlib.h>


/** @brief Initialise the static heap.
 *
 * @note This must be called before any other operations can be made on the
 * heap.
 */
extern void
allocator_init(void);


/** @brief Allocate a block of memory of a given size.
 *
 * @param size  The size (in octets) to allocate.
 *
 * @returns     A pointer to the allocated block, or `NULL` if the block was
 *              not able to be allocated.
 */
extern void *
allocator_malloc(size_t size);


/** @brief Free the block of memory at the given address.
 *
 * Must be given a pointer to a block of memory that was allocated using
 * `allocator_malloc`.
 *
 * @param p     A pointer to the start of the memory to free.
 */
extern void
allocator_free(void *p);
