# Phase 0: C语言零基础入门

## 学习目标
从零开始掌握C语言基础概念，为后续课程学习打下坚实基础。

## 本阶段学习内容

### 0.1 什么是编程？(5分钟)
编程就是用计算机能理解的语言告诉计算机要做什么。

### 0.2 第一个C程序

```c
#include <stdio.h>  // 引入标准输入输出库

int main() {
    printf("Hello, World!\n");  // 打印文字到屏幕
    return 0;  // 程序正常结束
}
```

**讲解:**
- `#include <stdio.h>` - 包含标准输入输出库
- `int main()` - 主函数，程序从这里开始
- `printf()` - 打印函数
- `\n` - 换行符
- `return 0` - 返回0表示程序成功结束

---

## 主题1: 变量和数据类型

### 1.1 什么是变量？
变量是存储数据的容器。可以把变量想象成一个有标签的盒子。

### 1.2 基本数据类型

| 类型 | 说明 | 大小 | 示例 |
|------|------|------|------|
| `int` | 整数 | 4字节 | 10, -5, 1000 |
| `float` | 单精度小数 | 4字节 | 3.14, -0.5 |
| `double` | 双精度小数 | 8字节 | 3.14159265 |
| `char` | 字符 | 1字节 | 'a', 'Z', '9' |

### 1.3 变量声明和使用

```c
#include <stdio.h>

int main() {
    // 声明变量
    int age = 18;
    float height = 1.75;
    char grade = 'A';

    // 使用变量
    printf("年龄: %d 岁\n", age);
    printf("身高: %.2f 米\n", height);
    printf("等级: %c\n", grade);

    return 0;
}
```

**格式化输出符号:**
- `%d` - 整数
- `%f` - 小数
- `%.2f` - 保留2位小数
- `%c` - 字符

### 1.4 练习1
声明以下变量并打印：
- 姓名 (用字符串)
- 年龄 (整数)
- 身高 (小数)
- 是否学生 (用整数0或1表示)

---

## 主题2: 输入输出

### 2.1 输出函数 printf()

```c
printf("这是一段文字\n");
printf("数字是: %d\n", 42);
printf("两个数字: %d 和 %f\n", 10, 3.14);
```

### 2.2 输入函数 scanf()

```c
#include <stdio.h>

int main() {
    int number;
    printf("请输入一个数字: ");
    scanf("%d", &number);  // &number 表示变量的地址
    printf("你输入的数字是: %d\n", number);
    return 0;
}
```

**重要:** `scanf` 中变量前必须加 `&` (取地址符)

### 2.3 练习2
编写程序：
1. 询问用户姓名
2. 询问用户年龄
3. 输出: "你好 [姓名]，你今年 [年龄] 岁了"

---

## 主题3: 运算符

### 3.1 算术运算符

```c
int a = 10, b = 3;

printf("%d + %d = %d\n", a, b, a + b);   // 13
printf("%d - %d = %d\n", a, b, a - b);   // 7
printf("%d * %d = %d\n", a, b, a * b);   // 30
printf("%d / %d = %d\n", a, b, a / b);   // 3 (整数除法)
printf("%d %% %d = %d\n", a, b, a % b);  // 1 (取余)
```

### 3.2 关系运算符

```c
int a = 5, b = 10;

printf("%d == %d: %d\n", a, b, a == b);  // 0 (假)
printf("%d < %d: %d\n", a, b, a < b);    // 1 (真)
printf("%d > %d: %d\n", a, b, a > b);    // 0 (假)
```

**注意:** C语言中，1表示真，0表示假

### 3.3 逻辑运算符

```c
int a = 5, b = 10, c = 15;

printf("%d && %d: %d\n", a < b, b < c);  // 1 (且)
printf("%d || %d: %d\n", a > b, b < c);  // 1 (或)
printf("!%d: %d\n", a == b);             // 1 (非)
```

### 3.4 练习3
编写程序：
1. 输入矩形的长和宽
2. 计算并输出面积和周长

---

## 主题4: 控制结构

### 4.1 if-else 语句

```c
#include <stdio.h>

int main() {
    int score;
    printf("请输入分数: ");
    scanf("%d", &score);

    if (score >= 60) {
        printf("及格了！\n");
    } else {
        printf("不及格...\n");
    }

    return 0;
}
```

### 4.2 if-else if-else

```c
int score;
printf("请输入分数: ");
scanf("%d", &score);

if (score >= 90) {
    printf("等级: A\n");
} else if (score >= 80) {
    printf("等级: B\n");
} else if (score >= 70) {
    printf("等级: C\n");
} else if (score >= 60) {
    printf("等级: D\n");
} else {
    printf("等级: F\n");
}
```

### 4.3 switch 语句

```c
int day;
printf("输入星期几(1-7): ");
scanf("%d", &day);

switch (day) {
    case 1: printf("星期一\n"); break;
    case 2: printf("星期二\n"); break;
    case 3: printf("星期三\n"); break;
    case 4: printf("星期四\n"); break;
    case 5: printf("星期五\n"); break;
    case 6: printf("星期六\n"); break;
    case 7: printf("星期日\n"); break;
    default: printf("输入错误！\n");
}
```

### 4.4 练习4
编写程序：
1. 输入一个年份
2. 判断是否为闰年
   - 能被4整除但不能被100整除，或能被400整除

---

## 主题5: 循环

### 5.1 for 循环

```c
// 打印1到10
for (int i = 1; i <= 10; i++) {
    printf("%d ", i);
}
printf("\n");
```

**for循环结构:** `for(初始化; 条件; 更新)`

### 5.2 while 循环

```c
int i = 1;
while (i <= 10) {
    printf("%d ", i);
    i++;
}
printf("\n");
```

### 5.3 do-while 循环

```c
int i = 1;
do {
    printf("%d ", i);
    i++;
} while (i <= 10);
printf("\n");
```

### 5.4 循环示例

```c
// 计算1到100的和
int sum = 0;
for (int i = 1; i <= 100; i++) {
    sum += i;
}
printf("1到100的和是: %d\n", sum);

// 打印九九乘法表
for (int i = 1; i <= 9; i++) {
    for (int j = 1; j <= i; j++) {
        printf("%d*%d=%d ", j, i, i*j);
    }
    printf("\n");
}
```

### 5.5 break 和 continue

```c
// break - 跳出循环
for (int i = 1; i <= 10; i++) {
    if (i == 5) break;  // 当i=5时跳出
    printf("%d ", i);
}
// 输出: 1 2 3 4

// continue - 跳过本次循环
for (int i = 1; i <= 10; i++) {
    if (i == 5) continue;  // 跳过i=5
    printf("%d ", i);
}
// 输出: 1 2 3 4 6 7 8 9 10
```

### 5.6 练习5
编写程序：
1. 计算 n! (阶乘)
2. 打印斐波那契数列前20项
3. 判断一个数是否为质数

---

## 综合练习 (20题)

### 基础题 (1-10)
1. 编写程序，将摄氏温度转换为华氏温度
2. 计算圆的面积和周长
3. 判断一个数是奇数还是偶数
4. 找出三个数中的最大值
5. 判断一个字符是数字、字母还是其他
6. 计算1到n之间所有偶数的和
7. 反转一个数字 (如123 → 321)
8. 判断一个数是否为水仙花数
9. 打印ASCII码表
10. 简单计算器 (加减乘除)

### 进阶题 (11-15)
11. 打印各种图形 (直角三角形、金字塔等)
12. 猜数字游戏
13. 找出1到1000内的所有完数
14. 打印菱形图案
15. 模拟ATM机菜单

### 挑战题 (16-20)
16. 打印心形图案
17. 简单的石头剪刀布游戏
18. 数字金字塔
19. 简单的记账程序
20. 学生成绩管理系统 (简化版)

---

## 学习检查清单

完成Phase 0前，确保你能：
- [ ] 理解变量和数据类型
- [ ] 会使用 printf 和 scanf
- [ ] 掌握各种运算符
- [ ] 熟练使用 if-else 和 switch
- [ ] 熟练使用 for、while、do-while
- [ ] 完成至少20道练习题
- [ ] 能独立编写100行以上的程序

## 下一步
完成Phase 0后，进入Phase 1学习Linux环境配置。
