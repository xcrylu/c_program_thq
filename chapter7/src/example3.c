#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

static int max(int a, int b)
{   
    int z;
    if (a > b) z = a;
    else z = b;
    return z;
}

int max_4(int a, int b, int c, int d)
{
    int m = max(a, b);
    m = max(m, c);
    m = max(m, d);
    return m;
}

void example3()
{
    int a, b, c, d, maxv;
    printf("例题3: 请4个数的最大值\n\n");
    printf("请输入4个数：");
    scanf("%d%d%d%d", &a, &b, &c, &d);
    maxv = max_4(a, b, c, d);
    printf("max = %d\n", maxv);
}
