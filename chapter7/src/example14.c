#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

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



void example14()
{
	printf("例题14: 汉诺塔问题(递归函数的应用)\n\n");
	int num;
	printf("请输入汉诺塔的盘子数量：");
	scanf("%d", &num);
	
	// 检查输入是否合法（盘子数量必须为正整数）
	if (num <= 0) {
			printf("错误：盘子数量必须是正整数！\n");
			return 1;
	}
	
	printf("\n汉诺塔移动步骤（共 %d 步）：\n", (1 << num) - 1);  // 总步数公式：2^n - 1
		
	hanoi(num, 'A', 'B', 'C');  // 初始柱子为A、B、C
	
	return 0;

}
