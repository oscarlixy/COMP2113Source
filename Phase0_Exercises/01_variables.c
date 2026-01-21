/*
 * Phase 0 - 主题1: 变量和数据类型
 * 文件: 01_variables.c
 */

#include <stdio.h>

int main() {
    // ========== 1. 基本变量声明 ==========

    // int - 整数 (正数、负数、零)
    int age = 18;
    int temperature = -5;

    // float - 单精度小数
    float height = 1.75f;
    float weight = 65.5f;

    // double - 双精度小数（更精确）
    double pi = 3.14159265359;

    // char - 字符（用单引号）
    char grade = 'A';
    char symbol = '#';

    // ========== 2. 打印变量 ==========

    printf("===== 变量示例 =====\n\n");

    // %d 是整数的占位符
    printf("年龄: %d 岁\n", age);
    printf("温度: %d 度\n\n", temperature);

    // %f 是小数的占位符
    printf("身高: %f 米\n", height);
    printf("体重: %f 公斤\n\n", weight);

    // %.2f 保留2位小数
    printf("身高: %.2f 米\n", height);
    printf("体重: %.1f 公斤\n\n", weight);

    // %.lf 可以指定更多小数位
    printf("圆周率: %.11lf\n\n", pi);

    // %c 是字符的占位符
    printf("等级: %c\n", grade);
    printf("符号: %c\n\n", symbol);

    // ========== 3. 变量的运算 ==========

    int a = 10, b = 3;

    printf("===== 运算示例 =====\n");
    printf("a = %d, b = %d\n\n", a, b);

    printf("a + b = %d\n", a + b);   // 13
    printf("a - b = %d\n", a - b);   // 7
    printf("a * b = %d\n", a * b);   // 30
    printf("a / b = %d\n", a / b);   // 3 (整数除法，舍弃小数)
    printf("a %% b = %d\n", a % b);  // 1 (取余数)

    // 注意：打印百分号需要用 %%
    // 因为 % 在 printf 中是特殊字符

    return 0;
}
