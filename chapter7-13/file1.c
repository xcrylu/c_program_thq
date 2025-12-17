// file1.c : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

int main()
{
    extern void enter_string(char str[]);
    extern void delete_string(char str[], int ch);
    extern void print_string(char str[]);

    char c;
    char str[80];
    
    printf("输入一个段文字，不要超过79个字符：");
    enter_string(str);
    printf("输入要删除的字符：");
    scanf("%c", &c);
    delete_string(str, c);
    printf("删除字符[%c]后的字符串：",c);
    print_string(str);

    return 0;
}

