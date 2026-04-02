# my_malloc

> **VERSION 0.0.1**
> **2026.4.X**
>

## 项目简介 Description

**my_malloc** 是一个模仿 **C语言** 内存管理的一个内存分配器，是一个学习性质的项目，旨在理解内存分配方法

- 设计背景：学习内存分配原理，以及内存分配算法，基于 ***CSAPP 第9章*** ，以及 ***[C语言动态内存管理](https://cppreference.cn/w/c/memory)***

-----

## 功能特性 Features

- **块结构**
    > ***my_allocator.h***
    >
    - **struct mem_block_t**
        - **struct mem_block_head_t**
            - **next_head**
            - **size**
        - **body**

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
    - **my_free**

## 快速开始 Getting Start

> **>= C98**

## 文件结构

```text
```

## END

