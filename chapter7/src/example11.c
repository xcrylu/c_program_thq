#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

// 全局变量，作用范围为变量定义位置开始到文件结束
//全局变量生命周期：整个程序运行期间
//全局变量作用范围：整个程序
//全部变量默认初值：0
//

int Row, Column;

static float highest_score(float array[4][5])
{
    float max = array[0][0];
    Row = 0;
    Column = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 5; j++) {
            if (array[i][j] > max) {
                max = array[i][j];
                Row = i;
                Column = j;
            }
        }
    }
    return max;
}

void example11()
{
    printf("例题11: 求最大成绩（使用二维数组作函数参数）\n\n");
    float score[4][5] = { {61,73,85,87,90},
                          {72,84,66,88,78},
                          {75,87,93.5,81,96},
                          {65,85,64,88,78}
    };
    sort((int*)score, 12);
    printf("\n最高成绩是：%6.2f\n", highest_score(score));
    printf("Student No.is %d\n Course No.is %d\n", Row, Column);
}
