#ifndef MY_ALLOCATOR_H
#define MY_ALLOCATOR_H

#include <stddef.h>
#include <unistd.h>

/* 内存块定义 */
//
// 主要是为了构建空闲链表

/*
 * #mem_block_head_t#
 * +----------------+
 * | prev           |           [mem_block_head_t*]     // 块头指针，指向上一个块
 * | next           |           [mem_block_head_t*]     // 块头指针，指向下一个块
 * | size           |           [size_t]                // 块大小
 * |                |
 * +----------------+
 *
*/
typedef struct mem_block_head_t {
    struct mem_block_head_t *prev;
    struct mem_block_head_t *next;
    size_t size;
} mem_block_head_t;

/*
 * #mem_block_t#
 * +------------+
 * | block_head |               [mem_block_head_t]      // 块头
 * | body       |               [void]                  // 有效载荷大小 = 块大小 - 块头大小
 * |            |
 * +------------+
 *
*/
typedef struct mem_block_t {
    struct mem_block_head_t block_head;
    // body
} mem_block_t;


/*
 * 需要一个 空闲链表
 * 不用管理已分配对象的链表，因为，已分配对象由用户自行管理
 *
*/

/* 内部函数声明 */

// 扩展堆函数
void extend_heap(size_t size);

// 查找合适的空闲内存空间
mem_block_t *find_fit(size_t asize);

// 分割块
void split_block(mem_block_t *block, size_t asize);

// 合并空间
void coalesce(mem_block_t *block);

#endif
