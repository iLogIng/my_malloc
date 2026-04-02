#ifndef MY_MALLOC_C
#define MY_MALLOC_C

#include <string.h>

#include "my_malloc.h"
#include "my_allocator.h"

// 16字节对齐
#define ALIGNMENT 16
#define ALIGN(size) (((size) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1))

void *my_malloc(size_t size) {
    if(size == 0)
        return NULL;

    init_allocator();

    size_t aligned_size = ALIGN(size);
    size_t asize = aligned_size + sizeof(mem_block_head_t) + sizeof(size_t);
    if (asize < MIN_BLOCK_SIZE) asize = MIN_BLOCK_SIZE;

    mem_block_t *block = find_fit(asize);
    if (block == NULL) {
        extend_heap(asize);
        block = find_fit(asize);
        if (block == NULL) {
            return NULL;
        }
    }

    split_block(block, asize);

    SET_FLAG(&block->block_head, BLOCK_FLAG_USING);
    size_t *foot = (size_t*)BLOCK_FOOT(block);
    *foot = (*foot & BLOCK_SIZE_MASK) | BLOCK_FLAG_USING;

    return BLOCK_BODY(block);
}

void *my_calloc(size_t nmemb, size_t size) {
    size_t total = nmemb * size;

    void *ptr = my_malloc(total);
    if (ptr)
        memset(ptr, 0, total);
    return ptr;
}

void *my_realloc(void *ptr, size_t size) {
    if (ptr == NULL)
        return my_malloc(size);

    if (size == 0) {
        my_free(ptr);
        return NULL;
    }

    mem_block_t *block = (mem_block_t*)((char*)ptr - sizeof(mem_block_head_t));
    size_t total_size = GET_SIZE(&block->block_head);
    size_t old_user_size = total_size - sizeof(mem_block_head_t) - sizeof(size_t);
    size_t aligned_size = ALIGN(size);
    if (aligned_size <= old_user_size)
        return ptr;

    void *new_ptr = my_malloc(size);
    if (new_ptr) {
        memcpy(new_ptr, ptr, old_user_size);
        my_free(ptr);
    }
    return new_ptr;
}

void my_free(void *ptr) {
    // 依据 cppreferrence 中对free的描述，传入一个空指针，不做任何操作
    if (ptr == NULL)
        return;

    mem_block_t *block = (mem_block_t*)((char*)ptr - sizeof(mem_block_head_t));
    SET_FLAG(&block->block_head, BLOCK_FLAG_UNUSE);
    size_t *foot = (size_t*)BLOCK_FOOT(block);
    *foot = (*foot & BLOCK_SIZE_MASK) | BLOCK_FLAG_UNUSE;

    coalesce(block);
}

#endif
