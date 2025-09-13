# Heap Allocator ♻

A simple implementation of a static heap allocator.

`allocator.h` exposes 3 functions:

- `allocator_init` must be called before any other heap allocations can be
  made, and initialises the heap with an initial free block.

- `allocator_malloc` will allocate a block of a given size and return a
  pointer to the start of the block. Will return `NULL` if there wasn't
  enough free space to allocate.

- `allocator_free` will free the block at the given address, and must be
  called using a pointer that was returned from `allocator_malloc`.

`main.c` provides a simple interface for testing the allocator, although its
best used alongside a debugger like `gdb` for more control and visibility over
allocations.

## Implementation

Utilises a first-fit allocation method, along with a free list for keeping
track of free blocks.

Initially, the entire heap consists of a single block, which will be split up
into smaller blocks as allocations are made.

Adjacent free blocks are merged back into larger blocks to minimise
fragmentation.
