#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

int age(int n)
{
    int c;
    if (n == 1)
        c = 10;
    else
        c = age(n - 1) + 2;
    return c;
}

void example4()
{
    printf("例题4: 递归法计算年龄\n\n");
    printf("age = %d\n", age(5));
}
