#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

void printArray1d(int array[], int n)
{
    for (int i = 0; i < n; i++) {
        printf("%d  ", array[i]);
    }
}

void sort(int array[], int n)
{
    int i, j, k, t;
    for (i = 0; i < n; i++) {
        k = i;
        for (j = i + 1; j < n; j++) {
            if (array[k] > array[j]) k = j;
        }
        t = array[i];
        array[i] = array[k];
        array[k] = t;
    }
}

void example9()
{
    printf("例题9: 使用选择法排序一维数组（一维数组函数参数）\n\n");
    int score[12] = { 99,88,55,66,77,88,77,88,68,57,12,98 };
    printf("排序前：\n");
    printArray1d(score, 12);
    sort(score, 12);
    printf("\n排序后：\n");
    printArray1d(score, 12);
}
