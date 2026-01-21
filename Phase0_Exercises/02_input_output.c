/*
 * Phase 0 - 主题2: 输入输出
 * 文件: 02_input_output.c
 *
 * 核心概念:
 * 1. printf() - 输出到屏幕
 * 2. scanf() - 从键盘获取输入
 * 3. &符号 - 取地址（scanf必须用！）
 */

#include <stdio.h>

int main() {
    // ========== 示例1: 整数输入 ==========
    int age;

    printf("请输入你的年龄: ");
    scanf("%d", &age);  // 注意：&age 不是 age！

    printf("你今年 %d 岁\n\n", age);


    // ========== 示例2: 小数输入 ==========
    float height;

    printf("请输入你的身高(米): ");
    scanf("%f", &height);

    printf("你的身高是 %.2f 米\n\n", height);


    // ========== 示例3: 字符输入 ==========
    char grade;

    printf("请输入你的等级(A-F): ");
    scanf(" %c", &grade);  // 注意：%c 前面有个空格！

    printf("你的等级是 %c\n\n", grade);


    // ========== 示例4: 多个输入 ==========

    // 方法1: 分别提示和输入
    int weight;
    printf("请输入体重(公斤): ");
    scanf("%d", &weight);

    // 方法2: 一次性输入多个值
    int a, b, c;
    printf("请输入三个整数(用空格分隔): ");
    scanf("%d %d %d", &a, &b, &c);

    printf("三个数的和是: %d\n\n", a + b + c);


    // ========== 示例5: 常见问题 ==========

    // 问题1: scanf中忘记加&
    int number;
    // scanf("%d", number);    // 错误！会导致程序崩溃
    scanf("%d", &number);      // 正确

    // 问题2: %c前面的空格
    char ch1, ch2;
    scanf("%c", &ch1);         // 可能读到上一次输入留下的回车
    scanf(" %c", &ch2);        // 空格会跳过空白字符

    return 0;
}
