// chapter9.cpp 
//

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <malloc.h>

struct Student {
	int id;
	char name[20];
	char sex;
	int age;
	float score;
	char address[30];
};
// 例题1，定义结构体变量并使用	
void example9_1(void)
{
	struct student
	{
		int num;
		char name[20];
		char sex;
		char addr[30];
	}student1 = { 1001,"ZhangSan",'M',"Beijing" };

	printf("No:%d\nname:%s\nsex:%c\naddress:%s\n", student1.num,student1.name,student1.sex,student1.addr);

	//return 0;
}
// 例题2，输入两个学生的学号、姓名和成绩，编程输出成绩较高的学生学号、姓名和成绩
void example9_2(void)
{
	struct Student {
		int num;
		char name[20];
		float score;
	}student1,student2;
		
	scanf("%d%s%f", &student1.num, &student1.name, &student1.score);
	scanf("%d%s%f", &student2.num, &student2.name, &student2.score);
	
	if (student1.score > student2.score) {
		printf("%d %s %6.2f", student1.num, student1.name, student1.score);
	}
	else {
		printf("%d %s %6.2f", student2.num, student2.name, student2.score);
	}	
	
	//return 0;
}

//例题9-3 有3个候选人每个选民只能投票选一人，要求编写一个统计选票的程序，先后输入被选入姓名，最后输出个人的票结果。
void example9_3(void)
{
	struct persion{
		char name[20];
		int count;
	}leader[3] = { "li",0, "zhang",0,"fu",0 };
	
	char leader_name[20];

	for (int i = 0; i < 10; i++) {
		scanf("%s", leader_name);
		for (int j = 0; j < 3; j++) {
			if (strcmp(leader_name, leader[j].name) == 0) {
				leader[j].count++;
			}
		}
	}

	printf("\nResult:\n");
	for (int i = 0; i < 3; i++) {
		printf("%6s:%d\n", leader[i].name, leader[i].count);
	}

	//return 0;
}

//例题9-4 有N个学生的信息（包括学号，姓名，成绩），要求按照成绩的高低顺序输出个学生的成绩
void example9_4(void)
{
//#define N 5
	struct student {
		int num;
		char name[20];
		float score;
	};

	struct student stu[5] = { {10100,"Zheng",78},{10101,"Wang",98.5},{10102,"Li",86},{10103,"Ling",73.5},{10104,"Fun",100} };
	struct student tmp;

	//printf("The order is :\n");
	//选择法排序
	for (int i = 0; i < 5 - 1; i++) {
		int k = i;
		for (int j = i + 1; j < 5; j++) {
			if (stu[j].score > stu[k].score) {
				k = j;
			}
		}
		tmp = stu[i];
		stu[i] = stu[k];
		stu[k] = tmp;
	}

	printf("The order is :\n");
	for (int i = 0; i < 5; i++) {
		printf("%6d %8s %6.2f\n", stu[i].num, stu[i].name, stu[i].score);
	}
}

// 例题9.5 通过结构题指针输出结构体变量中成员的信息

void example9_5(void) {

	struct student {
		int num;
		char name[20];
		char sex;
		float score;
	};
	struct student student1;
	struct student* p;
	
	p = &student1;

	student1.num = 10101;
	strcpy(student1.name, "Li Lin");
	student1.sex = 'M';
	student1.score = 98.5;

	printf("No.:%d\nname:%s\nsex:%c\nscore:%6.2f\n", student1.num, student1.name, student1.sex, student1.score);
	printf("\nNo.:%d\nname:%s\nsex:%c\nscore:%6.2f\n", (*p).num, (*p).name, (*p).sex, (*p).score);

}

//例题9-6 将3个学生的信息放在结构题数组中，要求输出全部学生的信息

void example9_6() {
	struct student {
		int num;
		char name[20];
		char sex;
		int age;
	};
	struct student stu[3] = {
		{101, "Li",'M', 18,},
		{102, "Zhang", 'F',19},
		{103, "Wang",'M', 20}
	};
	struct student* p = stu;
	for (int i = 0; i < 3; i++) {
		printf("%5d %-20s %2c %4d\n", p[i].num, p[i].name, p[i].sex, p[i].age);
	}
}

// 例题 9-7 有N个结构体变量stu，内涵学生学号，姓名和三门课程的成绩。
// 要求输出平均成绩最高学生的信息，包括学号、姓名和三门课程的成绩。
#define N 3
struct student {
	int num;
	char name[20];
	int score[3];
	float avg;
};

void input(struct student* p, int n)
{
	for (int i = 0; i < n; i++) {
		printf("Input student %d info: num name score1 score2 score3\n", i + 1);
		scanf("%d %s %d %d %d", &p[i].num, p[i].name, &p[i].score[0], &p[i].score[1], &p[i].score[2]);
		p[i].avg = (p[i].score[0] + p[i].score[1] + p[i].score[2]) / 3.0;
	}
}

struct student max(struct student* p, int n)
{
	struct student max = p[0];
	for (int i = 1; i < n; i++) {
		if (p[i].avg > max.avg) {
			max = p[i];
		}
	}
	return max;
}

void print(struct student max)
{
	printf("Max avg student info: num %d name %s score1 %d score2 %d score3 %d avg %.2f\n",
		max.num, max.name, max.score[0], max.score[1], max.score[2], max.avg);
}

void example9_7(void)
{
	struct student stu[N];
	input(stu, N);
	struct student max_stu = max(stu, N);
	printf("\n");
	print(max_stu);
}

#define NUll 0l
struct studentl {
	int num;
	float score;
	struct studentl* next;
};

//例题9-8 建立一个简单链表，它由3个学生数据的结点组成，每个结点包含学号、姓名和指向下一个结点的指针next。
// 输出个结点信息。
void example9_8(void)
{
	struct studentl stu1, stu2, stu3, * head, * p;
	stu1.num = 101;
	stu1.score = 90;
	stu1.next = &stu2;
	stu2.num = 102;
	stu2.score = 85;
	stu2.next = &stu3;
	stu3.num = 103;
	stu3.score = 95;
	stu3.next = NULL;
	head = &stu1;
	p = head;
	while (p != NULL) {
		printf("num %d score %f\n", p->num, p->score);
		p = p->next;
	}
}

//例题9-9 建立一个有2名学生学号和成绩数据的单向链表
void example9_9(void)
{
	struct studentl* head, * p;
	// 输入第一个学生的学号和成绩
	head = p = (struct studentl*)malloc(sizeof(struct studentl));
	if (head == NULL) return;
	scanf("%d%f", &p->num, &p->score);

	// 输入第二个学生的学号和成绩
	p = (struct studentl*)malloc(sizeof(struct studentl));
	if (p == NULL) {
		free(head);
		return;
	}
	scanf("%d%f", &p->num, &p->score);

	// 连接第一个学生和第二个学生
	head->next = p;
	p->next = NULL;

	// 输出链表中的所有学生信息
	p = head;
	int i = 1;
	while (p != NULL) {
		printf("node %d: %5d%6.2f\n", i, p->num, p->score);
		p = p->next;
		i++;
	}
	free(head->next);
	free(head);
}


//例题9-10 口袋中有红、黄、蓝、白、黑5种颜色的球，
// 每次从中取出3个球，问得到3种不同颜色球的可排列，输出每种排列的情况。
void example9_10(void)
{
	const char* COLOR[5] = { "Red","Yellow","Blue","White","Black" };
	enum color { Red, Yellow, Blue, White, Black };
	enum color i, j, k;
	int n=0;
	for (i = Red; i <= Black; i++) {
		for (j = Red; j <= Black; j++) {
			if (i != j) {
				for (k = Red; k <= Black; k++) {
					if (i != j && j != k && i != k) {
						n++;
						printf("%2d: %10s %10s %10s\n", n, COLOR[i], COLOR[j], COLOR[k]);
					}
				}
			}
		}
	}


	printf("Total:%d\n", n);
}
