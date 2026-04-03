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
    // [head]
    size_t size_flag;
    struct mem_block_head_t *prev;
    struct mem_block_head_t *next;
    char padding[8];                    // 占位，保证 16字节 对齐
} mem_block_head_t;

/*
 * #mem_block_t#
 * +------------+
 * | block_head |               [mem_block_head_t]      // 块头
 * | body       |               [void]                  // 有效载荷大小 = 块大小 - 块头大小
 * | block_foot |               [size_t]                // 块脚
 * +------------+
 *
*/
typedef struct mem_block_t {
    // [head]
    struct mem_block_head_t block_head;
    // [body]
    // [foot]
} mem_block_t;

/* 块标记 */

/** 块未被使用 */
#define BLOCK_FLAG_UNUSE 0
/** 块正在使用 */
#define BLOCK_FLAG_USING 1

/* 块元信息宏 */

/** 块大小掩码 */
#define BLOCK_SIZE_MASK (~(size_t)0x1)
/** 块标记掩码 */
#define BLOCK_FLAG_MASK 0x1
/** 获取块大小 */
#define GET_SIZE(header) ((header)->size_flag & BLOCK_SIZE_MASK)
/** 设置块大小 */
#define SET_SIZE(header, sz) ((header)->size_flag = (sz))
/** 获取块标记 */
#define GET_FLAG(header) ((header)->size_flag & BLOCK_FLAG_MASK)
/** 设置块标记 */
#define SET_FLAG(header, fl) ((header)->size_flag = ((header)->size_flag & ~BLOCK_FLAG_MASK) | (fl))


/* 块部分获取 */

/** 块头 */
#define BLOCK_HEAD(block) (mem_block_head_t*)(block)
/** 块体 */
#define BLOCK_BODY(block) ((char*)(block) + sizeof(mem_block_head_t))
/** 块脚 */
#define BLOCK_FOOT(block) ((char*)(block) + GET_SIZE(BLOCK_HEAD(block)) - sizeof(size_t))

/** 最小块大小 */
#define MIN_BLOCK_SIZE (sizeof(mem_block_head_t) + sizeof(size_t))

/*
 * 需要一个 空闲链表
 * 不用管理已分配对象的链表，因为，已分配对象由用户自行管理
 *
*/

/* 内部函数声明 */

// 初始化
void init_allocator();

// 扩展堆函数
void extend_heap(size_t size);

// 查找合适的空闲内存空间
mem_block_t *find_fit(size_t asize);

// 分割块
void split_block(mem_block_t *block, size_t asize);

// 合并空间
void coalesce(mem_block_t *block);

#endif
