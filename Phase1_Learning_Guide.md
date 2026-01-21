# Phase 1: Linux环境与开发工具

## 学习目标
配置C语言开发环境，掌握Linux基础命令和编译流程。

---

## 主题1: Linux基础

### 1.1 什么是Linux？
Linux是一个开源操作系统，广泛用于服务器和开发环境。

### 1.2 常用命令

```bash
# ========== 文件操作 ==========
ls              # 列出当前目录文件
ls -la          # 详细列出（包含隐藏文件）

cd <目录>        # 切换目录
cd ..           # 返回上一级
cd ~            # 返回家目录
pwd             # 显示当前路径

# ========== 文件管理 ==========
mkdir <名字>    # 创建目录
rmdir <名字>    # 删除空目录
rm <文件>       # 删除文件
rm -r <目录>    # 删除目录（递归）
rm -rf <目录>   # 强制删除（危险！）

cp <源> <目标>  # 复制文件
cp -r <源> <目标> # 复制目录
mv <源> <目标>  # 移动/重命名

# ========== 查看文件 ==========
cat <文件>      # 显示全部内容
more <文件>     # 分页显示
head -n 10 <文件> # 显示前10行
tail -n 10 <文件> # 显示后10行

# ========== 其他 ==========
clear           # 清屏
history         # 命令历史
man <命令>      # 查看帮助
```

### 1.3 绝对路径 vs 相对路径

```bash
# 绝对路径（从根目录/开始）
/home/user/code/project.c

# 相对路径（从当前目录开始）
./project.c     # 当前目录
../project.c    # 上一级目录
code/project.c  # 子目录
```

---

## 主题2: C语言编译流程

### 2.1 编译的四个步骤

```
源码(.c) → 预处理 → 编译 → 汇编 → 链接 → 可执行文件
   ↓         ↓       ↓       ↓       ↓
 预处理     汇编码   目标码   可执行  最终程序
```

### 2.2 使用gcc编译

```bash
# 基本编译
gcc hello.c -o hello

# 分步编译（查看中间过程）
gcc -E hello.c -o hello.i      # 预处理
gcc -S hello.i -o hello.s      # 编译到汇编
gcc -c hello.s -o hello.o      # 汇编到目标码
gcc hello.o -o hello           # 链接成可执行文件

# 常用选项
gcc -Wall hello.c -o hello     # 显示所有警告
gcc -g hello.c -o hello        # 包含调试信息
gcc -O2 hello.c -o hello       # 优化等级2

# 编译多个文件
gcc main.c utils.c -o program
```

### 2.3 运行程序

```bash
./hello        # 运行hello程序
```

---

## 主题3: Makefile基础

### 3.1 为什么需要Makefile？

编译大型项目时，每次都手打gcc命令很麻烦。Makefile可以自动化编译。

### 3.2 基本语法

```makefile
# 格式: 目标: 依赖
#         命令

# 变量定义
CC = gcc
CFLAGS = -Wall -g

# 目标: 依赖文件
hello: hello.o
    $(CC) hello.o -o hello

hello.o: hello.c
    $(CC) -c hello.c -o hello.o

# 清理
clean:
    rm -f hello hello.o
```

**注意:** 命令前必须是**Tab**，不是空格！

### 3.3 使用make

```bash
make           # 执行第一个目标
make hello     # 执行指定目标
make clean     # 清理生成文件
```

### 3.4 完整示例

```makefile
# Makefile 示例
CC = gcc
CFLAGS = -Wall -g
TARGET = myprogram

# 最终目标
$(TARGET): main.o utils.o
    $(CC) main.o utils.o -o $(TARGET)

# 依赖关系
main.o: main.c utils.h
    $(CC) $(CFLAGS) -c main.c

utils.o: utils.c utils.h
    $(CC) $(CFLAGS) -c utils.c

# 清理
clean:
    rm -f *.o $(TARGET)

# 重新编译
rebuild: clean all
```

---

## 主题4: 代码风格与规范

### 4.1 命名规范

```c
// 变量名：小写，下划线分隔
int student_age;
float average_score;

// 常量：全大写，下划线分隔
#define MAX_SIZE 100
#define PI 3.14159

// 函数名：小写，下划线分隔
int calculate_average(int a, int b);

// 结构体：小写，下划线分隔
struct student_info {
    char name[50];
    int age;
};
```

### 4.2 缩进与格式

```c
// 使用4个空格或1个Tab缩进
int main() {
    int x = 10;

    if (x > 0) {
        printf("Positive\n");
    } else {
        printf("Non-positive\n");
    }

    return 0;
}
```

### 4.3 注释规范

```c
// 单行注释：简短说明

/*
 * 多行注释：
 * 用于详细说明函数功能、参数、返回值
 */

/**
 * @brief 计算两数之和
 * @param a 第一个数
 * @param b 第二个数
 * @return 两数之和
 */
int add(int a, int b) {
    return a + b;
}
```

---

## 主题5: Shell脚本基础

### 5.1 第一个Shell脚本

```bash
#!/bin/bash
# 这是注释

echo "Hello, World!"
echo "Current directory: $(pwd)"
```

保存为 `test.sh`，运行：
```bash
chmod +x test.sh  # 添加执行权限
./test.sh         # 运行
```

### 5.2 变量

```bash
#!/bin/bash

name="Oscar"
echo "My name is $name"

# 使用变量
count=10
echo "Count is $count"

# 命令替换
current_dir=$(pwd)
files=$(ls)
echo "Current: $current_dir"
echo "Files: $files"
```

### 5.3 条件判断

```bash
#!/bin/bash

age=18

if [ $age -ge 18 ]; then
    echo "Adult"
else
    echo "Minor"
fi

# 文件判断
if [ -f "test.c" ]; then
    echo "File exists"
fi
```

### 5.4 循环

```bash
#!/bin/bash

# for循环
for i in {1..10}; do
    echo "Number: $i"
done

# while循环
count=1
while [ $count -le 5 ]; do
    echo "Count: $count"
    count=$((count + 1))
done
```

---

## 综合练习

### 练习1: 目录操作
1. 创建项目目录结构
2. 编写简单的C程序
3. 编写Makefile
4. 编译并运行

### 练习2: Shell脚本
编写一个脚本，自动编译所有.c文件

### 练习3: 代码格式化
给定一段格式混乱的代码，按照规范重新格式化

---

## 学习检查清单

完成Phase 1前，确保你能：
- [ ] 熟练使用Linux基础命令
- [ ] 理解编译流程
- [ ] 会用gcc编译程序
- [ ] 能编写简单Makefile
- [ ] 了解代码风格规范
- [ ] 会写简单Shell脚本
- [ ] 配置好开发环境

## 下一步
完成Phase 1后，进入Phase 2学习函数与数组。
