#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pthread.h>

#include "my_malloc.h"

/** 辅助函数：打印测试结果 */
static void test_pass(const char *msg_string) {
    printf("[PASS] %s\n", msg_string);
}

/** 基础分配与释放 */
void test_basic_alloc_free() {
    int *p = my_malloc(sizeof(int));
    assert(p != NULL);
    *p = 42;
    assert(*p == 42);
    my_free(p);
    test_pass("basic alloc/free");
}

/** 零大小和空指针 */
void test_zero_and_null() {
    void *p1 = my_malloc(0);
    assert(p1 == NULL);
    my_free(NULL);
    test_pass("zero size and NULL free");
}

/** 内存对齐验证 */
void test_alignment() {
    for (int i = 1; i <= 100; i++) {
        void *p = my_malloc(i);
        assert(p != NULL);
        assert(((unsigned long)p & 15) == 0);  // 16字节对齐
        my_free(p);
    }
    test_pass("alignment (16-byte)");
}

/** 多个分配交错释放，测试合并功能 */
void test_interleaved_free() {
    void *p1 = my_malloc(100);
    void *p2 = my_malloc(200);
    void *p3 = my_malloc(300);
    // 中间空闲
    my_free(p2);
    // 应与 p2 合并
    my_free(p1);
    my_free(p3);
    // 再次分配一个大块，应能使用合并后的空间
    void *p4 = my_malloc(500);
    assert(p4 != NULL);
    my_free(p4);
    test_pass("interleaved free & coalesce");
}

/** 边界条件：极小分配和极大分配 */
void test_edge_sizes() {
    // 分配一个非常小的堆
    void *p1 = my_malloc(1);
    assert(p1 != NULL);
    my_free(p1);

    // 尝试分配一个非常大的堆，进行堆扩展
    size_t huge = 1024 * 1024;
    void *p2 = my_malloc(huge);
    assert(p2 != NULL);
    my_free(p2);
    test_pass("edge sizes (1 byte and 1 MB)");
}

/** 测试 calloc 和 realloc */
void test_calloc_realloc() {
    int *arr = my_calloc(10, sizeof(int));
    assert(arr != NULL);
    for (int i = 0; i < 10; i++) assert(arr[i] == 0);
    arr[5] = 123;

    // realloc 扩大
    int *arr2 = my_realloc(arr, 20 * sizeof(int));
    assert(arr2 != NULL);
    assert(arr2[5] == 123);
    my_free(arr2);

    // realloc 缩小
    int *small = my_malloc(100 * sizeof(int));
    int *small2 = my_realloc(small, 10 * sizeof(int));
    assert(small2 == small);
    my_free(small2);
    test_pass("calloc and realloc");
}

/** 压力测试：随机分配释放 */
// 操作数宏
#define N_OPS 10000
void test_random_stress() {
    void *ptrs[N_OPS / 2] = {0};
    int idx = 0;
    for (int i = 0; i < N_OPS; i++) {
        int op = rand() % 2;
        if (op == 0 && idx < (int)(sizeof(ptrs)/sizeof(ptrs[0]))) {
            // 分配
            size_t sz = rand() % 256 + 1;
            ptrs[idx++] = my_malloc(sz);
            assert(ptrs[idx-1] != NULL);
        } else if (idx > 0) {
            // 释放
            int r = rand() % idx;
            my_free(ptrs[r]);
            ptrs[r] = ptrs[--idx];
        }
    }
    // 清理剩余
    for (int i = 0; i < idx; i++)
    {
        my_free(ptrs[i]);
    }
    test_pass("random stress (10k ops)");
}

/** 多线程并发测试 */
// 线程数量宏
#define THREAD_COUNT 4
// 每线程操作
#define ITER_PER_THREAD 5000

// 线程工作
static void *thread_worker(void *arg) {
    long id = (long)arg;
    void *ptrs[100] = {0};
    int idx = 0;
    for (int i = 0; i < ITER_PER_THREAD; i++) {
        int op = rand() % 3;
        if (op == 0 && idx < 100) {
            size_t sz = rand() % 128 + 1;
            ptrs[idx++] = my_malloc(sz);
            assert(ptrs[idx-1] != NULL);
        } else if (idx > 0) {
            int r = rand() % idx;
            my_free(ptrs[r]);
            ptrs[r] = ptrs[--idx];
        }
    }
    for (int i = 0; i < idx; i++)
    {
        my_free(ptrs[i]);
    }
    return NULL;
}

// 多线程测试
void test_multithread() {
    pthread_t threads[THREAD_COUNT];
    srand(0x1234);
    for (long i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, thread_worker, (void*)i);
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }
    test_pass("multithread concurrency (4 threads)");
}

/** ==================================================== */

int main(void) {
    printf("===== my_malloc test suite =====\n");
    test_basic_alloc_free();
    test_zero_and_null();
    test_alignment();
    test_interleaved_free();
    test_edge_sizes();
    test_calloc_realloc();
    test_random_stress();
    test_multithread();
    printf("===== All tests passed! =====\n");
    return 0;
}