# Phase 4: 指针与内存管理 (Module 8)

## 学习目标
掌握C语言最重要也最难的概念：指针。理解内存管理，能够安全高效地使用指针。

---

## 主题1: 指针基础

### 1.1 什么是指针？

```
内存是一排"盒子"，每个盒子有地址：

地址：  1000    1004    1008    1012
内容：  [  42  ] [  10  ] [  3.14 ] [ 'A' ]
        ↑
       变量a

指针 = 存储地址的变量
```

### 1.2 指针声明与初始化

```c
int a = 42;       // 普通变量
int *p;           // 指针变量声明
p = &a;           // p存储a的地址

// 或者一行完成
int *p = &a;

// 解引用：访问指针指向的值
printf("%d\n", *p);  // 输出 42（a的值）
printf("%p\n", p);   // 输出 a的地址
```

### 1.3 两个关键符号

```c
int a = 10;
int *p = &a;

printf("%d\n", a);    // 10  - 变量的值
printf("%p\n", &a);   // 0x... - 变量的地址

printf("%p\n", p);    // 0x... - 指针存储的地址（和&a一样）
printf("%d\n", *p);   // 10  - 指针指向的值（和a一样）
```

| 符号 | 名称 | 作用 |
|------|------|------|
| `&` | 取地址符 | 获取变量的地址 |
| `*` | 解引用符 | 访问指针指向的值 |

### 1.4 指针与变量的关系

```c
int a = 10;
int *p = &a;

// 修改a的三种方式
a = 20;           // 直接修改
*p = 20;          // 通过指针修改
*&a = 20;         // 先取地址再解引用

printf("%d\n", a);   // 20
printf("%d\n", *p);  // 20
```

---

## 主题2: 指针与函数

### 2.1 值传递的问题

```c
void swap(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
    // 交换的是副本，原变量不变！
}

int main() {
    int x = 5, y = 10;
    swap(x, y);
    printf("x=%d, y=%d\n", x, y);  // x=5, y=10 没变！
    return 0;
}
```

### 2.2 使用指针修改外部变量

```c
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int x = 5, y = 10;
    swap(&x, &y);  // 传递地址
    printf("x=%d, y=%d\n", x, y);  // x=10, y=5 交换成功！
    return 0;
}
```

### 2.3 函数返回多个值

```c
// 用指针返回多个值
void get_stats(int arr[], int size, int *max, int *min, float *avg) {
    *max = arr[0];
    *min = arr[0];
    int sum = 0;

    for (int i = 0; i < size; i++) {
        if (arr[i] > *max) *max = arr[i];
        if (arr[i] < *min) *min = arr[i];
        sum += arr[i];
    }

    *avg = (float)sum / size;
}

int main() {
    int scores[] = {85, 92, 78, 95, 88};
    int max, min;
    float avg;

    get_stats(scores, 5, &max, &min, &avg);

    printf("Max: %d\n", max);  // 95
    printf("Min: %d\n", min);  // 78
    printf("Avg: %.2f\n", avg); // 87.60

    return 0;
}
```

---

## 主题3: 指针与数组

### 3.1 数组名即指针

```c
int arr[5] = {10, 20, 30, 40, 50};

// 数组名是首元素地址
printf("%p\n", arr);    // 数组首地址
printf("%p\n", &arr[0]); // 同上

// 两种访问方式等价
printf("%d\n", arr[2]);  // 30
printf("%d\n", *(arr + 2)); // 30
```

### 3.2 指针算术运算

```c
int arr[5] = {10, 20, 30, 40, 50};
int *p = arr;

printf("%d\n", *p);      // 10  (arr[0])
printf("%d\n", *(p+1));  // 20  (arr[1])
printf("%d\n", *(p+2));  // 30  (arr[2])

// p+1 移动一个int的大小（4字节）
printf("%p\n", p);       // 例如：0x1000
printf("%p\n", p+1);     // 例如：0x1004 (加了4字节)
```

### 3.3 用指针遍历数组

```c
int arr[5] = {10, 20, 30, 40, 50};

// 方法1: 数组下标
for (int i = 0; i < 5; i++) {
    printf("%d ", arr[i]);
}

// 方法2: 指针算术
for (int i = 0; i < 5; i++) {
    printf("%d ", *(arr + i));
}

// 方法3: 指针移动
int *p = arr;
for (int i = 0; i < 5; i++) {
    printf("%d ", *p);
    p++;  // 移动到下一个元素
}

// 方法4: 指针遍历
for (int *p = arr; p < arr + 5; p++) {
    printf("%d ", *p);
}
```

### 3.4 数组作为参数

```c
// 三种等价写法
void func1(int arr[], int size) { }
void func2(int *arr, int size) { }
void func3(int arr[5], int size) { }  // 5会被忽略

// 实际上都是指针！
void test(int arr[10]) {
    printf("%zu\n", sizeof(arr));  // 8（指针大小），不是40！
}
```

---

## 主题4: 指针进阶

### 4.1 指针数组 vs 数组指针

```c
// 指针数组：数组的每个元素都是指针
int *arr[3];  // 3个int*的数组

// 数组指针：指向数组的指针
int (*p)[3];  // 指向"长度为3的int数组"的指针

int arr[3] = {1, 2, 3};
p = &arr;     // p指向整个数组
```

### 4.2 函数指针

```c
// 函数指针声明
int (*func_ptr)(int, int);

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int main() {
    func_ptr = add;
    printf("%d\n", func_ptr(5, 3));  // 8

    func_ptr = subtract;
    printf("%d\n", func_ptr(5, 3));  // 2

    // 函数指针数组（回调函数）
    int (*operations[])(int, int) = {add, subtract};
    printf("%d\n", operations[0](5, 3));  // 8

    return 0;
}
```

### 4.3 const与指针

```c
int a = 10, b = 20;

// 1. 指向常量的指针（不能修改指向的值）
const int *p1 = &a;
*p1 = 15;  // 错误！
p1 = &b;   // 可以

// 2. 常量指针（指针本身不能变）
int * const p2 = &a;
*p2 = 15;  // 可以
p2 = &b;   // 错误！

// 3. 都不能改
const int * const p3 = &a;
*p3 = 15;  // 错误！
p3 = &b;   // 错误！
```

---

## 主题5: 动态内存分配

### 5.1 为什么需要动态分配？

```c
// 静态分配：编译时确定大小
int arr[100];  // 固定大小，可能浪费或不够

// 动态分配：运行时确定大小
int *arr;
int n;
scanf("%d", &n);
arr = (int*)malloc(n * sizeof(int));  // 按需分配
```

### 5.2 malloc和free

```c
#include <stdlib.h>

// malloc - 分配内存
int *p = (int*)malloc(sizeof(int));  // 分配1个int
if (p == NULL) {
    printf("内存分配失败\n");
    return 1;
}
*p = 42;
printf("%d\n", *p);
free(p);  // 释放内存

// 分配数组
int n = 5;
int *arr = (int*)malloc(n * sizeof(int));
if (arr == NULL) {
    printf("内存分配失败\n");
    return 1;
}

for (int i = 0; i < n; i++) {
    arr[i] = i * 10;
}

free(arr);  // 释放
```

### 5.3 calloc和realloc

```c
// calloc - 分配并初始化为0
int *p = (int*)calloc(5, sizeof(int));
// 等价于 malloc(5 * sizeof(int)) + memset(p, 0, ...)

// realloc - 重新分配大小
int *arr = (int*)malloc(5 * sizeof(int));
// ... 使用arr ...

// 需要更大空间
arr = (int*)realloc(arr, 10 * sizeof(int));
if (arr == NULL) {
    // 处理失败
}

free(arr);
```

### 5.4 内存泄漏

```c
// 错误：忘记free
int *p = (int*)malloc(sizeof(int));
*p = 42;
// 忘记 free(p);  // 内存泄漏！

// 正确做法
int *p = (int*)malloc(sizeof(int));
if (p != NULL) {
    *p = 42;
    // 使用p
    free(p);
    p = NULL;  // 防止悬空指针
}
```

---

## 主题6: 内存管理

### 6.1 内存布局

```
+------------------+  高地址
|    栈区          |  局部变量、函数参数
|   (Stack)        |  自动分配释放
+------------------+
|                 |
|     空闲区       |
|                 |
+------------------+
|    堆区          |  动态分配
|   (Heap)         |  malloc/free
+------------------+
| 全局/静态区      |  全局变量、static
+------------------+
|    代码区        |  程序代码
+------------------+  低地址
```

### 6.2 栈 vs 堆

| 特性 | 栈 | 堆 |
|------|------|------|
| 分配方式 | 自动 | 手动(malloc) |
| 释放方式 | 自动 | 手动(free) |
| 大小限制 | 小(通常几MB) | 大(受物理内存限制) |
| 速度 | 快 | 慢 |
| 碎片问题 | 无 | 有 |

```c
// 栈分配
int stack_arr[1000];  // 函数结束自动释放

// 堆分配
int *heap_arr = (int*)malloc(1000 * sizeof(int));
free(heap_arr);  // 必须手动释放
```

### 6.3 常见内存错误

```c
// 1. 悬空指针
int *p = (int*)malloc(sizeof(int));
free(p);
*p = 10;  // 错误！p指向的内存已释放

// 2. 重复释放
int *p = (int*)malloc(sizeof(int));
free(p);
free(p);  // 错误！

// 3. 内存泄漏
int *p = (int*)malloc(sizeof(int));
p = (int*)malloc(sizeof(int));  // 丢失第一块地址
// 应该先free第一个

// 4. 越界访问
int *arr = (int*)malloc(5 * sizeof(int));
arr[10] = 42;  // 错误！

// 5. 未初始化
int *p;  // 未初始化
*p = 10;  // 错误！p指向哪里？
```

---

## 综合练习

### 练习1: 指针基础
1. 实现strcpy
2. 实现strlen
3. 实现strcmp

### 练习2: 动态数组
实现动态增长数组：
- 初始容量10
- 超出时realloc翻倍
- 支持添加、删除元素

### 练习3: 链表
实现单向链表：
- 创建节点
- 插入、删除
- 查找、遍历

### 练习4: 二叉树
实现二叉搜索树：
- 插入节点
- 查找节点
- 前中后序遍历

---

## 学习检查清单

完成Phase 4前，确保你能：
- [ ] 理解指针概念
- [ ] 熟练使用&和*
- [ ] 会用指针修改函数外变量
- [ ] 理解指针与数组的关系
- [ ] 会用指针遍历数组
- [ ] 理解函数指针
- [ ] 会使用malloc/free
- [ ] 理解内存布局
- [ ] 避免常见内存错误
- [ ] 完成Assignment 2
- [ ] 完成Checkpoint练习

## 下一步
完成Phase 4后，进入Phase 5学习GDB调试和高级特性。
