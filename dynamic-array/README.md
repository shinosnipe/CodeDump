# Dynamic Array (Vec)

## 题目描述

实现一个“内存安全”的可变长数组（动态数组），使用 `malloc` / `realloc` / `free` 手动管理内存，类似 C++ 的 `std::vector`。

## 核心结构体

```c
typedef struct {
    void *data;          // 指向元素数组
    size_t elem_size;    // 每个元素大小（字节）
    size_t length;       // 当前元素个数
    size_t capacity;     // 实际分配的元素容量
} Vec;

## test code

```fish
gcc -g -O0 -o test_dynamic_array dynamic_array.c test.c
./test_dynamic_array
```


```
```
```
```
