#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

float average(float array[10])
{
    int i;
    float aver, sum = array[0];
    for (i = 1; i < 10; i++)
        sum += array[i];
    aver = sum / 10;
    return aver;
}

void example7()
{
    printf("例题7: 计算平均分(使用函数，计算数组平均值)\n\n");
    float score[10] = {99,88.55,66,77,88,77,88,68,57}, aver;
    aver = average(score);
    printf("平均分：%5.2f\n", aver);
}
