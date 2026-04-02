#include "my_allocator.h"

#define DEFAULT_PAGE_SIZE 4096
#define HAS_NO_ENOUGH_PLACE (void*)-1

/* 全局变量与初始化 */

/** 堆起始地址 */
static void
*heap_start = NULL;

/** 堆结束地址 */
static void
*heap_end = NULL;

/** 空闲链表表头指针 */
static mem_block_head_t
*free_list = NULL;

/* = = = = = = = = = = = = = = = = = = */

/** 初始化函数 */
static void init_allocator() {
    if (heap_start != NULL)
        return;
    // 调用 sbrk 获取一个页面大小
    heap_start = sbrk(DEFAULT_PAGE_SIZE);
    // 无足够空间
    if (heap_start == HAS_NO_ENOUGH_PLACE)
        exit(1);
    // 跟新结束地址
    heap_end = (char*)heap_start + DEFAULT_PAGE_SIZE;

    // 将申请的整个区域初始化为一个空闲块
    mem_block_t *block = (mem_block_t*)heap_start;
    size_t ft_size_flag = DEFAULT_PAGE_SIZE;
    SET_SIZE(&block->block_head, ft_size_flag);
    SET_FLAG(&block->block_head, BLOCK_FLAG_UNUSE);

    // 设置块脚
    size_t *foot = (size_t*)BLOCK_FOOT(block);
    *foot = ft_size_flag;

    // 初始化空闲链表
    block->block_head.prev = NULL;
    block->block_head.next = NULL;
    free_list = &block->block_head;
}

void extend_heap(size_t size) {
    // 确保扩展大小至少为最小块大小，并对齐到页大小
    size_t page_size = sysconf(_SC_PAGESIZE);
    size_t alloc_size = (size + page_size - 1) & ~(page_size - 1);
    void *new_heap = sbrk(alloc_size);
    if (new_heap == HAS_NO_ENOUGH_PLACE)
        return;
    // 跟新结束地址
    heap_end = (char*)new_heap + alloc_size;

    // 初始化新块
    mem_block_t *block = (mem_block_t*)new_heap;
    SET_SIZE(&block->block_head, alloc_size);
    SET_FLAG(&block->block_head, BLOCK_FLAG_UNUSE);
    size_t *foot = (size_t*)BLOCK_FOOT(block);
    *foot = alloc_size;

    // 将新块插入空闲链表，头插法
    block->block_head.prev = NULL;
    block->block_head.next = free_list;
    if (free_list)
        free_list->prev = &block->block_head;
    free_list = &block->block_head;

    // 尝试合并相邻块
    coalesce(block);
}

/** 查找合适空闲区块 */
mem_block_t *find_fit(size_t asize) {
    // 直接找到离空闲链表头最近的最合适块
    mem_block_head_t *cur = free_list;
    while (cur) {
        if (GET_SIZE(cur) >= asize) {
            return (mem_block_t*)cur;
        }
        cur = cur->next;
    }
    return NULL;
}

/** 分割块 */
void split_block(mem_block_t *block, size_t asize) {
    // 目前空闲块大小
    size_t block_size = GET_SIZE(&block->block_head);
    if (block_size >= asize + MIN_BLOCK_SIZE) {
        // 拆分块
        mem_block_t *next_block = (mem_block_t*)((char*)block + asize);
        size_t remain_size = block_size - asize;
        SET_SIZE(&next_block->block_head, remain_size);
        SET_FLAG(&next_block->block_head, BLOCK_FLAG_UNUSE);
        size_t *foot = (size_t*)BLOCK_FOOT(next_block);
        *foot = remain_size;
        SET_SIZE(&block->block_head, asize);

        // 调整空闲链表：将原块从链表中移除，插入剩余块
        // 若原块在空闲链表中，先移除原块
        if (block->block_head.prev) {
            block->block_head.prev->next = block->block_head.next;
        }
        else {
            free_list = block->block_head.next;
        }
        if (block->block_head.next) {
            block->block_head.next->prev = block->block_head.prev;
        }

        // 将拆分块插入空闲链表
        next_block->block_head.prev = NULL;
        next_block->block_head.next = free_list;
        if (free_list)
            free_list->prev = &next_block->block_head;
        free_list = &next_block->block_head;
    }
}

/** 从空闲链表中移除块 */
static void remove_from_free_list(mem_block_t *block) {
    mem_block_head_t *head = &block->block_head;
    if (head->prev) {
        head->prev->next = head->next;
    } else {
        free_list = head->next;
    }
    if (head->next) {
        head->next->prev = head->prev;
    }
    head->prev = NULL;
    head->next = NULL;
}

/** 头插法块插入 */
static void insert_into_free_list(mem_block_t *block) {
    mem_block_head_t *head = &block->block_head;
    head->prev = NULL;
    head->next = free_list;
    if (free_list) {
        free_list->prev = head;
    }
    free_list = head;
}

/** 合并块  */
/**
 * 1. 检测并合并 前 后 块
 * 2. 更新合并后的块元信息
 * 3. 移除空闲链表中的相应块
 * 4. 将合并后的块加入空闲链表
 */
void coalesce(mem_block_t *block) {
    // 当前块的大小
    size_t size = GET_SIZE(&block->block_head);
    // 合并后的块地址
    mem_block_t *merged = block;

    /** 1.1 向前合并 */
    if ((char*)block > (char*)heap_start) {
        size_t *prev_foot = (size_t*)((char*)block - sizeof(size_t));
        size_t prev_size = *prev_foot & BLOCK_SIZE_MASK;
        if ((*prev_foot & BLOCK_FLAG_MASK) == BLOCK_FLAG_UNUSE) {
            mem_block_t *prev_block = (mem_block_t*)((char*)block - prev_size);
            remove_from_free_list(prev_block);
            size += prev_size;
            merged = prev_block;
        }
    }

    /** 1.2 向后合并 */
    char *next_addr = (char*)merged + size;
    if (next_addr < (char*)heap_end) {
        mem_block_t *next_block = (mem_block_t*)next_addr;
        if (GET_FLAG(&next_block->block_head) == BLOCK_FLAG_UNUSE) {
            size_t next_size = GET_SIZE(&next_block->block_head);
            remove_from_free_list(next_block);
            size += next_size;
        }
    }

    /** 2. 更新合并后块元信息 */
    SET_SIZE(&merged->block_head, size);
    size_t *foot = (size_t*)BLOCK_FOOT(merged);
    *foot = size;

    /* 4. 将合并后的块插入空闲链表 */
    remove_from_free_list(merged);
    insert_into_free_list(merged);
}



