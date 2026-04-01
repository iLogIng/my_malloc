#ifndef MY_MALLOC_C
#define MY_MALLOC_C

#include "my_malloc.h"
#include "my_allocator.h"

void *my_malloc(size_t size)
{
    // 初始化分配器
    init_allocator();
}

void *my_calloc(size_t size);

void *my_realloc(size_t size);

void my_free(void *ptr);

#endif
