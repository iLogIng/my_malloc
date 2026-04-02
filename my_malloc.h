#ifndef MY_MALLOC_H
#define MY_MALLOC_H

#include "my_allocator.h"

/**
 * 分配 size 字节的内存空间
 * 返回指向该空间中对象的 void* 指针
*/
void *my_malloc(size_t size);

void *my_calloc(size_t nmemb,size_t size);

void *my_realloc(void *ptr, size_t size);

/**
 * 释放分配的 ptr 指针指向的内存空间
*/
void my_free(void *ptr);

#endif
