# Phase 5: 高级主题与调试 (Module 9)

## 学习目标
掌握C语言高级特性，学会使用GDB调试器，能够独立解决复杂bug。

---

## 主题1: 预处理器

### 1.1 #define - 宏定义

```c
// 常量定义
#define PI 3.14159
#define MAX_SIZE 100
#define DEBUG 1

// 宏函数
#define SQUARE(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define PRINT_INT(x) printf("%d = %d\n", #x, (x))

int main() {
    printf("PI = %.5f\n", PI);
    printf("5^2 = %d\n", SQUARE(5));
    printf("Max = %d\n", MAX(10, 20));
    PRINT_INT(age);  // 输出: age = 18
    return 0;
}
```

**注意：** 宏函数的参数要加括号，避免优先级问题！

```c
// 错误示例
#define SQUARE(x) x * x
int a = SQUARE(2 + 3);  // 展开为 2 + 3 * 2 + 3 = 11，不是25！

// 正确写法
#define SQUARE(x) ((x) * (x))
int a = SQUARE(2 + 3);  // 25
```

### 1.2 条件编译

```c
#define DEBUG 1

int main() {
    int x = 10;

#ifdef DEBUG
    printf("Debug: x = %d\n", x);  // 只在DEBUG定义时编译
#endif

#ifndef DEBUG
    printf("Release mode\n");
#endif

#if DEBUG == 1
    printf("Debug level 1\n");
#elif DEBUG == 2
    printf("Debug level 2\n");
#else
    printf("No debug\n");
#endif

    return 0;
}
```

### 1.3 常用预定义宏

```c
#include <stdio.h>

int main() {
    printf("文件名: %s\n", __FILE__);
    printf("行号: %d\n", __LINE__);
    printf("日期: %s\n", __DATE__);
    printf("时间: %s\n", __TIME__);
    printf("函数: %s\n", __func__);

    // 调试输出示例
    printf("[%s:%d] x = %d\n", __FILE__, __LINE__, 10);

    return 0;
}
```

### 1.4 #include和头文件

```c
// 系统头文件用<>
#include <stdio.h>
#include <stdlib.h>

// 自定义头文件用""
#include "myheader.h"
```

**头文件保护：**
```c
// myheader.h
#ifndef MYHEADER_H
#define MYHEADER_H

// 函数声明
void my_function(void);

#endif
```

---

## 主题2: 枚举类型

### 2.1 枚举定义

```c
// 定义枚举类型
enum Weekday {
    MONDAY,    // 0
    TUESDAY,   // 1
    WEDNESDAY, // 2
    THURSDAY,  // 3
    FRIDAY,    // 4
    SATURDAY,  // 5
    SUNDAY     // 6
};

// 使用枚举
enum Weekday today = WEDNESDAY;

if (today == WEDNESDAY) {
    printf("It's Wednesday!\n");
}
```

### 2.2 指定枚举值

```c
enum Color {
    RED = 1,
    GREEN = 2,
    BLUE = 4
};

enum Month {
    JAN = 1,
    FEB,     // 2
    MAR,     // 3
    // ...
    DEC      // 12
};
```

### 2.3 枚举与switch

```c
void print_day(enum Weekday day) {
    switch (day) {
        case MONDAY:
            printf("Monday\n");
            break;
        case TUESDAY:
            printf("Tuesday\n");
            break;
        // ...
        default:
            printf("Other day\n");
    }
}
```

---

## 主题3: 联合(Union)

### 3.1 联合定义

```c
// 联合：所有成员共享同一块内存
union Data {
    int i;
    float f;
    char str[20];
};

int main() {
    union Data data;

    data.i = 10;
    printf("data.i: %d\n", data.i);  // 10

    data.f = 3.14;
    printf("data.f: %.2f\n", data.f); // 3.14
    printf("data.i: %d\n", data.i);   // 垃圾值！被f覆盖了

    return 0;
}
```

### 3.2 联合 vs 结构体

```c
// 结构体：每个成员有独立内存
struct StructData {
    int i;     // 4字节
    char c;    // 1字节
    // 总大小：5字节（实际可能8字节，因为对齐）
};

// 联合：成员共享内存
union UnionData {
    int i;     // 4字节
    char c;    // 1字节（和i共享）
    // 总大小：4字节（最大的成员）
};

printf("%zu\n", sizeof(struct StructData));  // 可能是8
printf("%zu\n", sizeof(union UnionData));    // 4
```

### 3.3 联合的应用

```c
// 变体类型：可以是多种类型之一
enum Type { INT, FLOAT, STRING };

struct Variant {
    enum Type type;
    union {
        int i;
        float f;
        char str[50];
    } value;
};

void print_variant(struct Variant v) {
    switch (v.type) {
        case INT:
            printf("Int: %d\n", v.value.i);
            break;
        case FLOAT:
            printf("Float: %.2f\n", v.value.f);
            break;
        case STRING:
            printf("String: %s\n", v.value.str);
            break;
    }
}
```

---

## 主题4: 位运算

### 4.1 位运算符

```c
int a = 5;   // 0101
int b = 3;   // 0011

// 按位与 &
printf("%d\n", a & b);   // 0001 = 1

// 按位或 |
printf("%d\n", a | b);   // 0111 = 7

// 按位异或 ^
printf("%d\n", a ^ b);   // 0110 = 6

// 按位取反 ~
printf("%d\n", ~a);      // 1010...1010

// 左移 <<
printf("%d\n", a << 1);  // 1010 = 10

// 右移 >>
printf("%d\n", a >> 1);  // 0010 = 2
```

### 4.2 常用位操作

```c
// 设置第n位为1
#define SET_BIT(x, n) (x |= (1 << n))

// 清除第n位
#define CLEAR_BIT(x, n) (x &= ~(1 << n))

// 切换第n位
#define TOGGLE_BIT(x, n) (x ^= (1 << n))

// 检查第n位
#define CHECK_BIT(x, n) (x & (1 << n))

int flags = 0;
SET_BIT(flags, 2);        // 设置第2位
if (CHECK_BIT(flags, 2)) {
    printf("Bit 2 is set\n");
}
CLEAR_BIT(flags, 2);      // 清除第2位
```

---

## 主题5: GDB调试器

### 5.1 编译调试版本

```bash
# 必须加 -g 选项
gcc -g program.c -o program
```

### 5.2 GDB基础命令

```bash
# 启动GDB
gdb ./program

# ========== 常用命令 ==========

# 运行程序
(gdb) run
(gdb) r

# 设置断点
(gdb) break main           # 在main函数断点
(gdb) break 15             # 在第15行断点
(gdb) break my_function    # 在my_function断点

# 查看断点
(gdb) info breakpoints

# 删除断点
(gdb) delete 1             # 删除断点1

# ========== 单步执行 ==========

# next: 下一行（不进入函数）
(gdb) next
(gdb) n

# step: 下一行（进入函数）
(gdb) step
(gdb) s

# continue: 继续执行到下一个断点
(gdb) continue
(gdb) c

# ========== 查看变量 ==========

# print: 打印变量值
(gdb) print x
(gdb) p x

(gdb) print arr[5]
(gdb) p *p

# display: 每次停止都显示
(gdb) display x

# 查看调用栈
(gdb) backtrace
(gdb) bt

# 切换栈帧
(gdb) frame 2

# 查看局部变量
(gdb) info locals

# 查看当前代码
(gdb) list

# ========== 其他命令 ==========

# 查看类型
(gdb) whatis x

# 修改变量值
(gdb) set variable x = 10

# 退出GDB
(gdb) quit
(gdb) q
```

### 5.3 GDB调试示例

```c
// debug_me.c
#include <stdio.h>

int main() {
    int sum = 0;
    for (int i = 1; i <= 10; i++) {
        sum += i;
    }
    printf("Sum: %d\n", sum);
    return 0;
}
```

```bash
$ gcc -g debug_me.c -o debug_me
$ gdb ./debug_me
(gdb) break main
Breakpoint 1 at 0x...
(gdb) run
Breakpoint 1, main () at debug_me.c:5
5           int sum = 0;
(gdb) display sum
1: sum = 0
(gdb) display i
2: i = 32767  (未初始化的垃圾值)
(gdb) n
7           for (int i = 1; i <= 10; i++) {
2: i = 1
(gdb) n
8               sum += i;
2: i = 1
1: sum = 0
(gdb) n
7           for (int i = 1; i <= 10; i++) {
2: i = 2
1: sum = 1
(gdb) continue
Continuing.
Sum: 55
[Inferior 1 (process ...) exited normally]
(gdb) quit
```

### 5.4 调试段错误

```c
// segfault.c
#include <stdio.h>

int main() {
    int *p = NULL;
    *p = 42;  // 段错误！
    return 0;
}
```

```bash
$ gcc -g segfault.c -o segfault
$ gdb ./segfault
(gdb) run
Program received signal SIGSEGV, Segmentation fault.
0x... in main () at segfault.c:6
6           *p = 42;
(gdb) backtrace
#0  main () at segfault.c:6
(gdb) print p
$1 = (int *) 0x0
(gdb)  # 找到问题：p是NULL指针
```

---

## 主题6: 高级调试技巧

### 6.1 条件断点

```bash
# 只在条件满足时停止
(gdb) break 15 if i == 5
(gdb) break my_function if x > 100
```

### 6.2 观察点

```bash
# 当变量值改变时停止
(gdb) watch x

# 当变量被读取时停止
(gdb) rwatch x

# 当变量被读写时停止
(gdb) awatch x
```

### 6.3 核心转储

```bash
# 启用核心转储
ulimit -c unlimited

# 运行程序（崩溃时生成core文件）
./program

# 用GDB分析
gdb ./program core

# 查看崩溃位置
(gdb) backtrace
```

### 6.4 Valgrind检测内存错误

```bash
# 安装Valgrind
sudo apt-get install valgrind

# 检测内存泄漏
valgrind --leak-check=full ./program

# 检测内存错误
valgrind ./program
```

---

## 综合练习

### 练习1: 位运算
1. 实现位图
2. 实现位域
3. 实现简单的加密

### 练习2: 联合应用
实现一个可以存储不同类型的数据结构

### 练习3: GDB调试
1. 故意写一段有bug的代码
2. 用GDB找出问题
3. 修复并验证

### 练习4: 项目
完成Assignment 3，应用所有学过的知识

---

## 学习检查清单

完成Phase 5前，确保你能：
- [ ] 理解预处理器的运作
- [ ] 会使用宏定义和条件编译
- [ ] 掌握枚举类型
- [ ] 理解联合的概念
- [ ] 掌握位运算
- [ ] 会使用GDB调试
- [ ] 能独立解决段错误
- [ ] 了解Valgrind
- [ ] 完成Assignment 3
- [ ] 完成Checkpoint练习

## 下一步
完成Phase 5后，进入Phase 6：Group Project。
