# my_malloc

> **START**
> **2026.3.29**
>
> **VERSION 1.0.0**
> **2026.4.2**
>

## 项目简介 Description

**my_malloc** 是一个模仿 **C语言** 内存管理的一个内存分配器，是一个学习性质的项目，旨在理解内存分配方法的实现

- 设计背景：学习内存分配原理，以及内存分配算法，基于 ***CSAPP 第9章*** ，以及 ***[C语言动态内存管理](https://cppreference.cn/w/c/memory)***

-----

## TODO

- [x] 添加内存对齐支持
- [x] 添加线程安全支持
- [ ] 实现分离空闲链表
- [ ] 使用 ***mmap** 实现内存分布
- [ ] 支持调试时堆打印


## 功能特性 Features

- **块结构**
    > ***my_allocator.h***
    >
    - **struct mem_block_t**
        - **\[head\]**
            - **struct mem_block_head_t**
                - **next_head**
                - **size**
        - **\[body\]**
            - 分配的内存空间
        - **\[foot\]**
            - **size_t** size | flag

- **分配器核心逻辑**
    > ***my_allocator.h***
    >
    - ***init_allocator***
        - 初始化堆、空闲链表
    - ***extend_heap***
        - 扩展堆大小，再申请一块堆内存
    - ***find_fit***
        - 寻找合适空闲块
    - ***split_block***
        - 分割块
    - ***coalesce***
        - 合并邻近空闲块

- **动态内存管理函数**
    > ***my_malloc.h***
    >
    - **my_malloc**
        - 分配内存
    - **my_calloc**
        - 分配内存并初始化
    - **my_realloc**
        - 扩展内存
    - **my_free**
        - 释放内存

### 内存对齐

基于 **<assert.h>** 头文件

在 ***my_alloctor.c*** 文件中添加静态断言支持

对 ***mem_block_head_t*** 中，添加 ***char padding\[8\]*** 进行占位，扩展为 16字节

### 线程安全

基于 ***<pthread.h>*** 头文件

实现基础

```cpp
#include <pthread.h>

static pthread_mutex_t alloc_mutex = PTHREAD_MUTEX_INITIALIZER;

#define ALLOC_MUTEX_LOCK()      pthread_mutex_lock(&alloc_mutex)
#define ALLOC_MUTEX_UNLOCK()    pthread_mutex_unlock(&alloc_mutex)
```

在对外接口中添加互斥锁，而非在内部函数中进行锁控制

- ***my_malloc.h***
    - **my_malloc**
    - **my_calloc**
    - **my_realloc**
    - **my_free**

## 快速开始 Getting Start

> **>= C98**
>

**构建可执行测试文件**
```bash
$ make test
```

**清理构建文件**
```bash
$ make clean
```

## 文件结构

```text
.
├── makefile
├── my_allocator.c
├── my_allocator.h
├── my_malloc.c
├── my_malloc.h
├── README.md
└── test.c
```

## END

