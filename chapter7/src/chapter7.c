//chapter7.cpp 第七章课本例题函数

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>


//1. 函数定义和调用
void printstar()
{
	printf("***************************\n");
}

void message()
{
	printf("How do you do?\n");
}

// 2 函数参数传递及返回值
int max(int a, int b)
{	
	int z;
	if (a > b) z = a;
	else z = b;

	return z;

	//return a > b ? a : b;
}

int max_4(int a, int b, int c, int d)
{
	int max(int, int);
	
	int m = max(a, b);
	m = max(m,c);
	m = max(m, d);
	
	return m;

	//return max(a, max(b, max(c, b)));
}

// 递归函数
int age(int n)
{
	int c;

	if (n == 1) 
		c = 10;
	else
		c = age(n - 1) + 2;

	return c;
}
// 递推与递归函数
long fac(int n) 
{
	long fac = 1;
	
	for (int i = 1; i <= n; i++)
		fac *= i;

	return fac;
}

long facv2(int n)
{
	int	fac;
	if (n == 1)
		fac = 1;
	else
		fac = n * facv2(n - 1);

	return fac;
}

//数组作为函数参数
int higher(int x, int y)
{
	int r = 0;
	if (x > y) 
		r = 1;
	else 
		if (x < y) 
			r = -1;
	
	return r;
}

float average(float array[10])
{
	int i;
	float aver, sum = array[0];
	
	for( i = 1;i<10;i++)
		sum += array[i];
	aver = sum / 10;

	return aver;
}

float averagev2(float array[], int n)
{
	int i;
	float aver, sum = array[0];

	for (i = 1; i < n; i++)
		sum += array[i];
	aver = sum / 10;

	return aver;
}

void sort(int array[], int n)
{
	int i, j, k, t;
	for (i = 0; i < n; i++) {
		//找出最大值的位置（索引）
		k = i;
		for (j = i + 1; j < n; j++) {
			if (array[k] > array[j]) k = j;
		}
		// 将最大值交换到最前面(与array[i]交换)
		t = array[i];
		array[i] = array[k];
		array[k] = t;
	}
}


void printArray1d(int array[], int n)
{
	for (int i = 0; i < n; i++) {
		printf("%d  ", array[i]);
	}
}

void inputArray1dData(int array[], int n)
{
	printf("输入整数%d个整数：", n);
	for (int i = 0; i < n; i++) {
		scanf("%d", &array[i]);
	}
}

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


/**
 * 汉诺塔递归函数
 * @param n：盘子数量
 * @param from：源柱子（初始放置盘子的柱子）
 * @param temp：中间柱子（辅助移动的柱子）
 * @param to：目标柱子（最终放置盘子的柱子）
 */
void hanoi(int n, char from, char temp, char to) {
	// 递归终止条件：只有1个盘子时，直接从源柱移到目标柱
	if (n == 1) {
		printf("将盘子 %d 从 %c 移到 %c\n", n, from, to);
		return;
	}

	// 步骤1：将n-1个盘子从源柱移到中间柱（借助目标柱）
	hanoi(n - 1, from, to, temp);

	// 步骤2：将第n个盘子（最大的盘子）从源柱直接移到目标柱
	printf("将盘子 %d 从 %c 移到 %c\n", n, from, to);

	// 步骤3：将n-1个盘子从中间柱移到目标柱（借助源柱）
	hanoi(n - 1, temp, from, to);
}

