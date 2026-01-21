# Phase 2: C语言核心基础 (Module 4-5)

## 学习目标
掌握函数、数组、编程规范，能够编写模块化的C程序。

---

## 主题1: 函数基础

### 1.1 为什么需要函数？
- 代码复用
- 模块化设计
- 提高可读性
- 便于调试

### 1.2 函数定义

```c
// 返回类型 函数名(参数列表) {
//     函数体
//     return 返回值;
// }

// 示例1: 无返回值，无参数
void say_hello() {
    printf("Hello, World!\n");
}

// 示例2: 有返回值，无参数
int get_number() {
    return 42;
}

// 示例3: 有返回值，有参数
int add(int a, int b) {
    return a + b;
}

// 示例4: 无返回值，有参数
void print_number(int num) {
    printf("Number: %d\n", num);
}
```

### 1.3 函数声明

```c
// 函数声明（原型）- 告诉编译器函数的存在
int add(int a, int b);
void print_result(int result);

int main() {
    int result = add(5, 3);
    print_result(result);
    return 0;
}

// 函数定义 - 实际实现
int add(int a, int b) {
    return a + b;
}

void print_result(int result) {
    printf("Result: %d\n", result);
}
```

### 1.4 参数传递：值传递

```c
// C语言是值传递！
void swap(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
    // 交换的是副本，不会影响原变量！
}

int main() {
    int x = 5, y = 10;
    swap(x, y);
    printf("x=%d, y=%d\n", x, y);  // x=5, y=10 没变！
    return 0;
}
```

**如何修改原变量？用指针！（Phase 4会讲）**

---

## 主题2: 变量作用域

### 2.1 局部变量

```c
void func() {
    int x = 10;  // 局部变量，只在函数内有效
    printf("%d\n", x);
}

int main() {
    int x = 20;  // 不同的x
    printf("%d\n", x);  // 20
    func();
    // printf("%d\n", x);  // 错误！func的x在这里不可见
    return 0;
}
```

### 2.2 全局变量

```c
int global_var = 100;  // 全局变量，所有函数都能访问

void func() {
    global_var = 200;  // 可以修改
}

int main() {
    printf("%d\n", global_var);  // 100
    func();
    printf("%d\n", global_var);  // 200
    return 0;
}
```

### 2.3 代码块作用域

```c
int main() {
    int x = 10;

    if (x > 0) {
        int y = 20;  // y只在if块内有效
        printf("%d, %d\n", x, y);
    }

    // printf("%d\n", y);  // 错误！y在这里不存在

    for (int i = 0; i < 10; i++) {
        // i只在for循环内有效
    }

    return 0;
}
```

---

## 主题3: 数组基础

### 3.1 一维数组

```c
// 声明和初始化
int numbers[5];              // 声明，未初始化
int scores[5] = {90, 85, 78, 92, 88};  // 声明并初始化
int arr[] = {1, 2, 3, 4, 5};  // 自动计算大小

// 访问数组元素（从0开始）
scores[0] = 95;  // 修改第一个元素
int first = scores[0];  // 95
int last = scores[4];   // 88
```

### 3.2 数组遍历

```c
int scores[5] = {90, 85, 78, 92, 88};

// for循环遍历
for (int i = 0; i < 5; i++) {
    printf("scores[%d] = %d\n", i, scores[i]);
}

// 计算数组长度
int length = sizeof(scores) / sizeof(scores[0]);

// 求和
int sum = 0;
for (int i = 0; i < 5; i++) {
    sum += scores[i];
}
printf("Sum: %d\n", sum);
printf("Average: %.2f\n", (float)sum / 5);
```

### 3.3 数组作为函数参数

```c
// 数组作为参数会退化为指针
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int numbers[5] = {1, 2, 3, 4, 5};
    print_array(numbers, 5);  // 必须传大小！
    return 0;
}
```

**重要:** 数组作为参数时，必须同时传递数组大小！

### 3.4 数组常见操作

```c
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

// 查找元素
int find_index(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;  // 找到，返回索引
        }
    }
    return -1;  // 没找到
}

// 反转数组
void reverse_array(int arr[], int size) {
    for (int i = 0; i < size / 2; i++) {
        int temp = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = temp;
    }
}
```

---

## 主题4: 编程调试技巧

### 4.1 printf调试法

```c
void buggy_function(int arr[], int size) {
    printf("DEBUG: Entering function\n");
    printf("DEBUG: size = %d\n", size);

    for (int i = 0; i < size; i++) {
        printf("DEBUG: i = %d, arr[i] = %d\n", i, arr[i]);
        // 处理逻辑...
    }

    printf("DEBUG: Exiting function\n");
}
```

### 4.2 常见错误

```c
// 错误1: 数组越界
int arr[5];
arr[5] = 10;  // 错误！索引是0-4
arr[10] = 20; // 错误！

// 错误2: 未初始化
int arr[5];
printf("%d\n", arr[0]);  // 未定义行为！

// 错误3: 忘记传数组大小
void print(int arr[]) {  // 错误！不知道大小
    for (int i = 0; i < ???; i++) {
        printf("%d\n", arr[i]);
    }
}

// 错误4: 返回局部变量的地址
int* wrong() {
    int x = 10;
    return &x;  // 错误！x在函数结束后被销毁
}
```

---

## 综合练习

### 练习1: 函数练习
1. 编写函数 `is_prime(int n)` 判断质数
2. 编写函数 `factorial(int n)` 计算阶乘
3. 编写函数 `gcd(int a, int b)` 求最大公约数

### 练习2: 数组练习
1. 找出数组中的第二大值
2. 删除数组中的重复元素
3. 合并两个有序数组
4. 实现冒泡排序

### 练习3: 综合应用
编写学生成绩管理程序：
- 输入学生成绩
- 计算平均分
- 找出最高/最低分
- 统计各等级人数

---

## 学习检查清单

完成Phase 2前，确保你能：
- [ ] 理解函数的定义、声明、调用
- [ ] 掌握参数传递（值传递）
- [ ] 理解变量作用域
- [ ] 熟练使用一维数组
- [ ] 会编写数组相关函数
- [ ] 能进行基本的调试
- [ ] 完成Checkpoint练习

## 下一步
完成Phase 2后，进入Phase 3学习字符串、文件、结构体。
