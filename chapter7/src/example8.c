#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

float averagev2(float array[], int n)
{
    int i;
    float aver, sum = array[0];
    for (i = 1; i < n; i++)
        sum += array[i];
    aver = sum / 10;
    return aver;
}

void example8()
{
    printf("例题8: 计算平均分(使用函数，计算数组平均值,带数组大小)\n\n");
    float score[12] = { 99,88,55,66,77,88,77,88,68,57,12,98}, aver;
    aver = averagev2(score,12);
    printf("平均分：%5.2f\n", aver);
}
