#include "my_allocator.h"

#define DEFAULT_PAGE_SIZE 4096
#define HAS_NO_ENOUGH_PLACE (void*)-1

/* 全局变量与初始化 */

/** 堆起始地址 */
static void
*heap_start = NULL;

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
    // 无足够空间 0xFF FF FF FF FF FF FF FF
    if (heap_start == HAS_NO_ENOUGH_PLACE)
        exit(1);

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

// 合并块
void coalesce(mem_block_t *block) {

}

