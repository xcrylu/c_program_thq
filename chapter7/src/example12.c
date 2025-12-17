#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

//注意 f变量的类型为static
//static局部变量：
//       生存期    —— 整个程序运行期间，
//       作用范围  —— 定义的函数
//       保存位置  —— 静态存储区
//
//    特点：
//        静态变量的初值为变量首次定义时确定（即初值由函数定义时确定，看似在函数调用时初始化，
//                                            其实不是，是在函数定义是初始化的，因此只初始化一次））
//        在函数每次调用后其值都将保持（本次函数调用时，其初值为上次调用后修改后的值。）

static long fac(int n)
{
    static int f = 1;
    f = f * n;
    return f;
}

void example12()
{
    printf("例题12: 使用静态变量计算阶乘\n\n");
    
   
    for (int i = 1; i <= 5; i++) {
        printf("%d! = %d\n", i, fac(i));
    }
    
}
