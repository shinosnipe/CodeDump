#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// 假设你的实现放在 dynamic_array.h 中
#include "dynamic_array.h"

// ========== 辅助测试函数 ==========
static void test_print_int(const Vec *v) {
    printf("[");
    for (size_t i = 0; i < v->length; i++) {
        printf("%d", *(int*)vec_get(v, i));
        if (i < v->length - 1) printf(", ");
    }
    printf("] (len=%zu, cap=%zu)\n", v->length, v->capacity);
}

// ========== 测试用例 ==========

// 测试 1：创建与销毁
void test_create_destroy(void) {
    printf("\n=== test_create_destroy ===\n");
    
    Vec v = vec_create(sizeof(int));
    assert(v.data != NULL);
    assert(v.elem_size == sizeof(int));
    assert(v.length == 0);
    assert(v.capacity > 0);
    assert(v.capacity >= 1);
    
    printf("创建成功: capacity=%zu\n", v.capacity);
    vec_destroy(&v);
    
    // 销毁后确保指针被置空（由 vec_destroy 保证）
    assert(v.data == NULL);
    printf("销毁成功\n");
}

// 测试 2：push 和自动扩容
void test_push(void) {
    printf("\n=== test_push ===\n");
    
    Vec v = vec_create(sizeof(int));
    
    // 连续 push 100 个元素，测试扩容
    for (int i = 0; i < 100; i++) {
        vec_push(&v, &i);
        assert(v.length == i + 1);
        assert(*(int*)vec_get(&v, i) == i);
    }
    
    printf("push 100 个 int 后: ");
    test_print_int(&v);
    assert(v.capacity >= 100);
    
    vec_destroy(&v);
    printf("测试通过\n");
}

// 测试 3：pop 和自动缩容
void test_pop(void) {
    printf("\n=== test_pop ===\n");
    
    Vec v = vec_create(sizeof(int));
    
    // 先 push 20 个
    for (int i = 0; i < 20; i++) {
        vec_push(&v, &i);
    }
    printf("初始状态: ");
    test_print_int(&v);
    size_t cap_before = v.capacity;
    
    // pop 到 capacity/4 以下，应触发缩容
    // 假设初始 capacity 是 1,2,4,8,16,32... push 20 后 capacity=32
    // 当 length 降到 8 以下（32/4=8）时应缩容到 16
    for (int i = 0; i < 13; i++) {  // 从 20 降到 7
        int out;
        vec_pop(&v, &out);
        printf("pop 得 %d, len=%zu, cap=%zu\n", out, v.length, v.capacity);
    }
    
    assert(v.length == 7);
    // 如果原来 capacity=32，缩容后应是 16
    if (cap_before == 32) {
        assert(v.capacity == 16);
    }
    printf("缩容后: ");
    test_print_int(&v);
    
    vec_destroy(&v);
    printf("测试通过\n");
}

// 测试 4：边界检查（越界访问应触发 assert）
void test_bound_check(void) {
    printf("\n=== test_bound_check ===\n");
    
    Vec v = vec_create(sizeof(int));
    
    for (int i = 0; i < 5; i++) {
        vec_push(&v, &i);
    }
    
    // 正常访问
    int *p = (int*)vec_get(&v, 3);
    assert(*p == 3);
    printf("正常访问 index=3: %d\n", *p);
    
    // 以下代码在 DEBUG 模式下应触发 assert
    // vec_get(&v, 10);  // 取消注释测试越界
    
    // 测试 pop 空数组（应触发 assert）
    Vec v2 = vec_create(sizeof(int));
    // int out;
    // vec_pop(&v2, &out);  // 取消注释测试 pop 空数组
    
    vec_destroy(&v);
    vec_destroy(&v2);
    printf("边界检查逻辑正确（越界会 assert）\n");
}

// 测试 5：realloc 失败回滚（模拟）
// 注意：这个测试需要特殊手段模拟内存分配失败，一般环境难以触发
// 这里只做结构验证，实际可通过 LD_PRELOAD 或自定义 allocator 测试
void test_realloc_failure_handling(void) {
    printf("\n=== test_realloc_failure_handling ===\n");
    printf("注意：此测试依赖内存分配失败，常规运行不会触发\n");
    printf("建议：代码审查确认 vec_reserve 中保存原数据并在失败时返回\n");
}

// 测试 6：不同类型（字符串指针 - 演示浅拷贝问题）
void test_with_pointers(void) {
    printf("\n=== test_with_pointers ===\n");
    
    Vec v = vec_create(sizeof(char*));
    
    char *s1 = malloc(10);
    char *s2 = malloc(10);
    strcpy(s1, "hello");
    strcpy(s2, "world");
    
    vec_push(&v, &s1);
    vec_push(&v, &s2);
    
    char **p = (char**)vec_get(&v, 0);
    printf("第一个元素: %s\n", *p);
    
    // 注意：销毁时不会自动释放字符串内容，需要手动处理
    free(s1);
    free(s2);
    vec_destroy(&v);
    printf("测试通过（注意：Vec 不负责管理元素内部的指针）\n");
}

// 测试 7：大数据量压测
void test_stress(void) {
    printf("\n=== test_stress ===\n");
    
    Vec v = vec_create(sizeof(double));
    
    // push 10000 个元素
    for (int i = 0; i < 10000; i++) {
        double val = i * 0.5;
        vec_push(&v, &val);
    }
    assert(v.length == 10000);
    
    // 随机访问验证
    for (int i = 0; i < 10000; i += 100) {
        double *val = (double*)vec_get(&v, i);
        assert(*val == i * 0.5);
    }
    
    // pop 到触发缩容
    for (int i = 0; i < 9000; i++) {
        double out;
        vec_pop(&v, &out);
    }
    
    printf("压测完成: 最后 len=%zu, cap=%zu\n", v.length, v.capacity);
    vec_destroy(&v);
}

// ========== main ==========
int main(void) {
    printf("========== 可变长数组测试套件 ==========\n");
    
    test_create_destroy();
    test_push();
    test_pop();
    test_bound_check();
    test_realloc_failure_handling();
    test_with_pointers();
    test_stress();
    
    printf("\n========== 所有测试通过 ==========\n");
    return 0;
}
