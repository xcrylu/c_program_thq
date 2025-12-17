#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>


float highest_score(float array[4][5])
{
    float max = array[0][0];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 5; j++) {
            if (array[i][j] > max) {
                max = array[i][j];
            }
        }
    }
    return max;
}

void example10()
{
    printf("例题10: 求最大成绩（使用二维数组作函数参数）\n\n");
    float score[4][5] = { {61,73,85,87,90},
                          {72,84,66,88,78},
                          {75,87,93.5,81,96},
                          {65,85,64,88,78}
                        };
    sort((int*)score, 12);
    printf("\n最高成绩是：%f\n", highest_score(score));
}
