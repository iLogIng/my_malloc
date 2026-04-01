#ifndef MY_ALLOCATOR_C
#define MY_ALLOCATOR_C

#include "my_allocator.h"

void extend_heap(size_t);

mem_block_t *find_fit(size_t asize);

void split_block(mem_block_t *block, size_t asize);

void coalesce(mem_block_t *block);

#endif
