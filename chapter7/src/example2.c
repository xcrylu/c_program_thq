#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

int max(int a, int b)
{   
    int z;
    if (a > b) z = a;
    else z = b;
    return z;
}

void example2()
{
    int a, b, c;
    printf("例题2: 求2个数的最大值\n\n");
    printf("请输入2个数：");
    scanf("%d%d", &a, &b);
    c = max(a, b);
    printf("max = %d\n", c);
}
