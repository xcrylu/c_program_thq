#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

long facv2(int n)
{
    int fac;
    if (n == 1)
        fac = 1;
    else
        fac = n * facv2(n - 1);
    return fac;
}

void example5()
{
    int n, y;
    printf("例题5: 计算阶乘\n\n");
    printf("输入一个整数:");
    scanf("%d", &n);
    y = facv2(n);
    printf(" %d 的阶乘是 %d\n", n, y);
}
