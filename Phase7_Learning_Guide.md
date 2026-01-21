# Phase 7: 考试准备

## 学习目标
系统复习所有知识点，完成历年真题，准备期末考试。

---

## 主题1: 知识点回顾

### 1.1 C语言基础

```c
// 数据类型
int, float, double, char
// 格式化输出
printf("%d %.2f %c\n", a, b, c);
// 输入
scanf("%d", &x);
```

### 1.2 控制结构

```c
// if-else
if (condition) {
    // ...
} else if (condition) {
    // ...
} else {
    // ...
}

// switch
switch (expression) {
    case 1: /* ... */ break;
    case 2: /* ... */ break;
    default: /* ... */
}

// 循环
for (init; condition; update) { /* ... */ }
while (condition) { /* ... */ }
do { /* ... */ } while (condition);
```

### 1.3 函数

```c
// 函数声明
int add(int a, int b);

// 函数定义
int add(int a, int b) {
    return a + b;
}

// 值传递 vs 指针传递
void swap_by_value(int a, int b);      // 不改变原变量
void swap_by_pointer(int *a, int *b);  // 改变原变量
```

### 1.4 数组

```c
// 一维数组
int arr[5] = {1, 2, 3, 4, 5};
arr[0] = 10;

// 二维数组
int matrix[3][4] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12}
};

// 数组作为参数
void func(int arr[], int size);
void func2(int matrix[][4], int rows);
```

### 1.5 指针

```c
// 指针基础
int *p = &a;    // p存储a的地址
*p = 10;        // 修改a的值

// 指针与数组
int arr[] = {1, 2, 3};
int *p = arr;
*(p+1) = 20;    // arr[1] = 20

// 动态内存
int *p = (int*)malloc(sizeof(int));
free(p);
```

### 1.6 字符串

```c
char str[] = "Hello";  // 字符数组
char *p = "World";     // 字符串常量

// 字符串函数
strlen(str);           // 长度
strcpy(dest, src);     // 复制
strcat(dest, src);     // 连接
strcmp(s1, s2);        // 比较
```

### 1.7 结构体

```c
struct Student {
    char name[50];
    int age;
};

struct Student s = {"Bob", 18};
s.age = 19;
struct Student *p = &s;
p->age = 20;  // 等价于 (*p).age = 20
```

### 1.8 文件操作

```c
FILE *fp = fopen("file.txt", "r");
if (fp == NULL) { /* 错误处理 */ }

fscanf(fp, "%d", &x);
fprintf(fp, "%d", x);

fclose(fp);
```

### 1.9 递归

```c
// 递归三要素
int factorial(int n) {
    if (n <= 1) return 1;           // 终止条件
    return n * factorial(n - 1);    // 递归调用
}
```

---

## 主题2: 常考题型

### 2.1 代码阅读题

```c
// 题目：输出什么？
int a[] = {1, 2, 3, 4, 5};
int *p = a;
printf("%d", *(p+2));  // 答案：3

int x = 5;
int *q = &x;
*q = 10;
printf("%d", x);  // 答案：10
```

### 2.2 代码填空

```c
// 反转数组
void reverse(int arr[], int size) {
    for (int i = 0; i < _____; i++) {  // 答案: size/2
        int temp = arr[i];
        arr[i] = arr[_____-1-i];      // 答案: size
        arr[size-1-i] = _____;        // 答案: temp
    }
}
```

### 2.3 找错题

```c
// 找出错误
void func() {
    int *p;
    *p = 10;              // 错误：p未初始化

    int arr[5];
    arr[10] = 20;         // 错误：数组越界

    char *s = "Hello";
    s[0] = 'h';           // 错误：字符串常量不可修改

    int *p = (int*)malloc(sizeof(int));
    // 忘记free(p)        // 内存泄漏
}
```

### 2.4 编程题

```c
// 1. 查找第二大的数
int find_second_max(int arr[], int size);

// 2. 判断回文
int is_palindrome(char str[]);

// 3. 链表操作
struct Node* reverse_list(struct Node* head);

// 4. 递归问题
int fibonacci(int n);
```

---

## 主题3: 重点难点

### 3.1 指针（最重要！）

```c
// 指针数组 vs 数组指针
int *arr[3];      // 指针数组
int (*p)[3];      // 数组指针

// 函数指针
int (*func_ptr)(int, int);
func_ptr = add;
int result = func_ptr(5, 3);

// 二级指针
int x = 10;
int *p = &x;
int **pp = &p;
printf("%d", **pp);  // 10
```

### 3.2 内存管理

```c
// malloc vs calloc
int *p1 = (int*)malloc(5 * sizeof(int));       // 未初始化
int *p2 = (int*)calloc(5, sizeof(int));        // 初始化为0

// realloc
int *p = (int*)malloc(5 * sizeof(int));
p = (int*)realloc(p, 10 * sizeof(int));

// 常见错误
free(p);      // 正确
free(p+1);    // 错误
free(p);      // 错误：重复释放
```

### 3.3 递归

```c
// 递归示例
// 1. 汉诺塔
void hanoi(int n, char from, char to, char aux) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", from, to);
        return;
    }
    hanoi(n-1, from, aux, to);
    printf("Move disk %d from %c to %c\n", n, from, to);
    hanoi(n-1, aux, to, from);
}
```

---

## 主题4: 历年真题练习

### 考试资源位置

```
Exam/
├── 2021-2022/
│   ├── Final_Exam.pdf
│   └── Mock_Exam.pdf
├── 2022-2023/
│   ├── Final_Exam.pdf
│   └── Mock_Exam.pdf
└── Quiz/
    ├── quiz1.pdf
    └── quiz2.pdf
```

### 练习建议

1. **按时间顺序**
   - 先做2021年真题
   - 再做2022年真题
   - 最后做模拟题

2. **限时训练**
   - 每套题限时完成
   - 模拟考试环境

3. **错题整理**
   - 记录做错的题
   - 分析错误原因
   - 重新做一遍

---

## 主题5: 模拟考试

### 模拟题示例

#### 第一部分：选择题（20题）

1. 以下哪个是正确的指针声明？
   A. int *p B. int& p C. int *p[] D. 以上都是
   答案：A

2. strlen("Hello\0World") 的结果是？
   A. 5 B. 10 C. 11 D. 未定义
   答案：A

#### 第二部分：阅读代码（10题）

```c
int x = 5;
int *p = &x;
*p = 10;
printf("%d", x);
```
输出：10

#### 第三部分：编程题（5题）

1. 编写函数，将字符串中的小写字母转为大写
2. 实现二分查找
3. 反转链表
4. 判断是否为完全二叉树
5. 实现简单的哈希表

---

## 主题6: 复习时间表

### 最后一周

```
周一：复习基础语法、控制结构
周二：复习函数、数组
周三：复习指针、内存管理
周四：复习字符串、文件、结构体
周五：复习递归、复杂算法
周六：做一套完整真题
周日：查漏补缺、休息
```

### 考前一天

1. 复习重点公式
2. 看错题本
3. 睡个好觉
4. 准备考试用品

---

## 主题7: 考试技巧

### 时间分配

```
选择题：30分钟
代码阅读：40分钟
编程题：90分钟
检查：10分钟
```

### 答题顺序

1. 先做简单的
2. 标记难题，稍后做
3. 别空着，不会也写点

### 代码规范

```c
// 清晰的变量命名
int max_value;  // 好
int x;          // 差

// 适当的注释
// 查找最大值
int find_max(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}
```

---

## 学习检查清单

考前确保：
- [ ] 复完所有9个模块
- [ ] 完成3套以上真题
- [ ] 整理出错题本
- [ ] 掌握指针和递归
- [ ] 能熟练编写链表操作
- [ ] 了解文件操作
- [ ] 会使用GDB调试
- [ ] 睡眠充足，状态良好

## 祝考试顺利！🎉

---

## 全部阶段完成！
恭喜你完成了COMP2113/ENGG1340的所有学习阶段！
