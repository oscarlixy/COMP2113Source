# Phase 3: 进阶编程 (Module 6-7)

## 学习目标
掌握多维数组、字符串、文件操作、结构体和递归。

---

## 主题1: 多维数组

### 1.1 二维数组

```c
// 声明和初始化
int matrix[3][4];  // 3行4列

// 完全初始化
int matrix[2][3] = {
    {1, 2, 3},
    {4, 5, 6}
};

// 部分初始化
int matrix[3][3] = {
    {1, 2, 3},
    {4, 5, 6}
    // 第三行自动为0
};

// 省略行数
int matrix[][3] = {
    {1, 2, 3},
    {4, 5, 6}
};
```

### 1.2 二维数组遍历

```c
int matrix[3][4] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12}
};

// 双重循环遍历
for (int i = 0; i < 3; i++) {      // 行
    for (int j = 0; j < 4; j++) {  // 列
        printf("%d ", matrix[i][j]);
    }
    printf("\n");
}
```

### 1.3 二维数组作为参数

```c
// 必须指定列数！
void print_matrix(int rows, int cols, int matrix[][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// 或者使用固定大小
void print_matrix_fixed(int matrix[3][4]) {
    // ...
}
```

### 1.4 矩阵运算

```c
// 矩阵加法
void add_matrices(int a[][3], int b[][3], int result[][3], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

// 矩阵转置
void transpose(int matrix[][3], int result[][3], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = matrix[j][i];
        }
    }
}
```

---

## 主题2: 字符串

### 2.1 字符串本质

```c
// C语言中，字符串是以'\0'结尾的字符数组
char str1[] = "Hello";  // 自动添加'\0'，实际大小为6

char str2[6] = {'H', 'e', 'l', 'l', 'o', '\0'};

// 错误示范：忘记'\0'
char str3[5] = {'H', 'e', 'l', 'l', 'o'};  // 不是有效字符串！
```

### 2.2 字符串输入输出

```c
char name[50];

// scanf读取字符串（遇到空格停止）
printf("Enter name: ");
scanf("%s", name);  // 注意：没有&
printf("Name: %s\n", name);

// fgets读取整行（包含空格）
printf("Enter full name: ");
fgets(name, 50, stdin);  // 最多读取49个字符
name[strcspn(name, "\n")] = '\0';  // 去掉换行符
printf("Full name: %s\n", name);

// printf输出字符串
printf("%s\n", name);
puts(name);  // 自动添加换行
```

### 2.3 常用字符串函数

```c
#include <string.h>

char str1[50] = "Hello";
char str2[] = "World";

// 1. strlen - 字符串长度（不包括'\0'）
int len = strlen(str1);  // 5

// 2. strcpy - 字符串复制
char dest[50];
strcpy(dest, str1);  // dest = "Hello"

// 3. strcat - 字符串连接
strcat(str1, str2);  // str1 = "HelloWorld"

// 4. strcmp - 字符串比较
int result = strcmp("abc", "abd");
if (result < 0) {
    printf("abc < abd\n");
} else if (result > 0) {
    printf("abc > abd\n");
} else {
    printf("abc == abd\n");
}

// 5. strchr - 查找字符
char *p = strchr(str1, 'e');  // 返回'e'的指针

// 6. strstr - 查找子串
char *p = strstr("Hello World", "World");  // 返回"World"的指针
```

### 2.4 字符串处理示例

```c
// 统计字符出现次数
int count_char(char str[], char target) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == target) {
            count++;
        }
    }
    return count;
}

// 反转字符串
void reverse_string(char str[]) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

// 判断回文
int is_palindrome(char str[]) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0;  // 不是回文
        }
    }
    return 1;  // 是回文
}
```

---

## 主题3: 文件操作

### 3.1 文件打开关闭

```c
#include <stdio.h>

FILE *fp;

// 打开文件
fp = fopen("test.txt", "r");  // 只读
if (fp == NULL) {
    printf("无法打开文件\n");
    return 1;
}

// 关闭文件
fclose(fp);
```

### 3.2 文件打开模式

| 模式 | 说明 |
|------|------|
| `"r"` | 只读，文件必须存在 |
| `"w"` | 只写，不存在则创建，存在则清空 |
| `"a"` | 追加，不存在则创建 |
| `"r+"` | 读写，文件必须存在 |
| `"w+"` | 读写，不存在则创建，存在则清空 |
| `"a+"` | 读写追加 |

### 3.3 字符读写

```c
// fgetc - 读取一个字符
FILE *fp = fopen("test.txt", "r");
if (fp != NULL) {
    char ch = fgetc(fp);
    while (ch != EOF) {  // EOF = End of File
        printf("%c", ch);
        ch = fgetc(fp);
    }
    fclose(fp);
}

// fputc - 写入一个字符
FILE *fp = fopen("output.txt", "w");
if (fp != NULL) {
    fputc('H', fp);
    fputc('i', fp);
    fclose(fp);
}
```

### 3.4 格式化读写

```c
// fprintf - 格式化写入
FILE *fp = fopen("data.txt", "w");
fprintf(fp, "Name: %s\n", "Oscar");
fprintf(fp, "Age: %d\n", 19);
fprintf(fp, "Score: %.2f\n", 95.5);
fclose(fp);

// fscanf - 格式化读取
FILE *fp = fopen("data.txt", "r");
char name[50];
int age;
float score;
fscanf(fp, "Name: %s\n", name);
fscanf(fp, "Age: %d\n", &age);
fscanf(fp, "Score: %f\n", &score);
fclose(fp);
```

### 3.5 文件处理示例

```c
// 统计文件行数
int count_lines(char filename[]) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return -1;

    int count = 0;
    char ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') {
            count++;
        }
    }
    fclose(fp);
    return count + 1;  // 最后一行可能没有换行符
}

// 复制文件
int copy_file(char src[], char dest[]) {
    FILE *fps = fopen(src, "r");
    FILE *fpd = fopen(dest, "w");

    if (fps == NULL || fpd == NULL) {
        if (fps) fclose(fps);
        if (fpd) fclose(fpd);
        return -1;
    }

    char ch;
    while ((ch = fgetc(fps)) != EOF) {
        fputc(ch, fpd);
    }

    fclose(fps);
    fclose(fpd);
    return 0;
}
```

---

## 主题4: 结构体

### 4.1 结构体定义

```c
// 定义结构体类型
struct Student {
    char name[50];
    int age;
    float score;
};

int main() {
    // 声明结构体变量
    struct Student s1;
    struct Student s2 = {"Alice", 18, 95.5};

    // 访问成员
    strcpy(s1.name, "Bob");
    s1.age = 19;
    s1.score = 88.5;

    printf("Name: %s, Age: %d, Score: %.1f\n",
           s1.name, s1.age, s1.score);

    return 0;
}
```

### 4.2 结构体数组

```c
struct Student students[3] = {
    {"Alice", 18, 95.5},
    {"Bob", 19, 88.5},
    {"Charlie", 20, 92.0}
};

// 遍历结构体数组
for (int i = 0; i < 3; i++) {
    printf("%s: %.1f\n", students[i].name, students[i].score);
}

// 查找最高分
float max_score = students[0].score;
int max_index = 0;
for (int i = 1; i < 3; i++) {
    if (students[i].score > max_score) {
        max_score = students[i].score;
        max_index = i;
    }
}
printf("Highest: %s with %.1f\n",
       students[max_index].name, max_score);
```

### 4.3 结构体指针

```c
struct Student s = {"Alice", 18, 95.5};
struct Student *p = &s;

// 两种访问方式
printf("%s\n", s.name);        // 直接访问
printf("%s\n", p->name);       // 指针访问（推荐）
printf("%s\n", (*p).name);     // 也可以
```

### 4.4 结构体与函数

```c
// 传递结构体（值传递）
void print_student(struct Student s) {
    printf("Name: %s, Age: %d\n", s.name, s.age);
}

// 传递结构体指针（更高效）
void update_score(struct Student *s, float new_score) {
    s->score = new_score;  // 或 (*s).score = new_score;
}

int main() {
    struct Student s = {"Alice", 18, 95.5};
    print_student(s);
    update_score(&s, 98.0);
    printf("New score: %.1f\n", s.score);
    return 0;
}
```

---

## 主题5: 递归

### 5.1 递归三要素

```c
返回类型 函数名(参数) {
    // 1. 终止条件（基准情况）
    if (终止条件) {
        return 基准结果;
    }

    // 2. 递归调用（问题规模缩小）
    return 函数名(更小的参数);
}
```

### 5.2 经典递归示例

```c
// 1. 阶乘 n! = n * (n-1)!
int factorial(int n) {
    if (n <= 1) {        // 终止条件
        return 1;
    }
    return n * factorial(n - 1);  // 递归调用
}

// 2. 斐波那契数列
int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// 3. 幂运算 x^n
int power(int x, int n) {
    if (n == 0) {
        return 1;
    }
    if (n % 2 == 0) {
        return power(x * x, n / 2);
    }
    return x * power(x, n - 1);
}

// 4. 最大公约数
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// 5. 数组求和
int sum_array(int arr[], int size) {
    if (size == 0) {
        return 0;
    }
    return arr[0] + sum_array(arr + 1, size - 1);
}

// 6. 二分查找
int binary_search(int arr[], int left, int right, int target) {
    if (left > right) {
        return -1;  // 没找到
    }

    int mid = left + (right - left) / 2;

    if (arr[mid] == target) {
        return mid;
    }

    if (arr[mid] > target) {
        return binary_search(arr, left, mid - 1, target);
    }
    return binary_search(arr, mid + 1, right, target);
}
```

### 5.3 递归 vs 迭代

```c
// 递归版本
int factorial_recursive(int n) {
    if (n <= 1) return 1;
    return n * factorial_recursive(n - 1);
}

// 迭代版本
int factorial_iterative(int n) {
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}
```

**注意：** 递归简洁但可能栈溢出，迭代更高效但可能不够直观。

---

## 综合练习

### 练习1: 二维数组
1. 矩阵乘法
2. 螺旋矩阵打印
3. 杨辉三角

### 练习2: 字符串
1. 实现 strcpy, strcat, strcmp
2. 单词计数
3. 简单的字符串加密/解密

### 练习3: 文件 + 结构体
编写学生成绩管理系统：
- 从文件读取学生数据
- 添加、删除、修改学生
- 排序并保存到文件

### 练习4: 递归
1. 汉诺塔
2. 全排列
3. 快速排序（递归实现）

---

## 学习检查清单

完成Phase 3前，确保你能：
- [ ] 熟练使用二维数组
- [ ] 掌握字符串处理
- [ ] 会进行文件读写操作
- [ ] 熟练使用结构体
- [ ] 理解递归概念和三要素
- [ ] 能编写递归函数
- [ ] 完成Assignment 1
- [ ] 完成Checkpoint练习

## 下一步
完成Phase 3后，进入Phase 4学习指针（最难点！）。
