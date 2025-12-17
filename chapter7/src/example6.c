#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

int higher(int x, int y)
{
    int r = 0;
    if (x > y)
        r = 1;
    else if (x < y)
        r = -1;
    return r;
}

void example6()
{
    printf("例题6: 比较A、B队积分，确定谁赢\n\n");
    int a[10] = { 1,1,3,1,1,1,1,1,1,1 }, b[10] = { 1,2,1,1,1,1,1,1,1,1 };
    int awincount = 0;
    int bwincount = 0;
    for (int i = 0; i < 10; i++) {
        int t = higher(a[i], b[i]);
        if (t == 1) {
            awincount++;
        }
        else {
            if (t == -1) {
                bwincount++;
            }
        }
    }
    if (awincount > bwincount) {
        printf("A 队赢了\n");
    }
    else {
        if (awincount < bwincount) {
            printf("B 队赢了\n");
        }
        else {
            printf("平局\n");
        }
    }
}
