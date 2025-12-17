#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

// 例题1，指针的定义和使用
int examp1e1(void) 
{
	int a, b;
	int* pointer_1, * pointer_2;

	a = 100, b = 10;
	pointer_1 = &a;
	pointer_2 = &b;

	printf("a=%d, b=%d\n", a, b);
	printf("*pointer_1=%d, *pointer_2=%d\n", *pointer_1, *pointer_2);

	return 0;
}

//例题2，使用指针的方法求最大最小值
int example2(void) 
{
	int* p1, * p2, *p, a, b;
	
	scanf("%d,%d", &a, &b);
	
	p1 = &a, p2 = &b;

	if (a < b) {
		p = p1, p1 = p2, p2 = p;
	}

	printf("a = %d,b = %d\n", a, b);
	printf("max = %d, min=%d\n", *p1, *p2);

	return 0;
}

// 指针版swap函数，能够交换变量值
void swap(int* p1,int* p2)
{
	int temp;
	temp = *p1;
	*p1 = *p2;
	*p2 = temp;
}

//错误版交换函数，编译错误，指针变量未赋初值（危险）
//void swap2(int* p1, int* p2)
//{
//	int *temp;
//	*temp = *p1;  //这句有问题
//	p1 = *p2;  //这句有问题
//	p2 = *temp;
//}

//未使用指针版交换函数，只能交换形参（临时变量），不能交换输入变量
//原因：参数传递原则： 单向，值传递
swap3(int x, int y)
{
	int temp;
	temp = x;
	x = y;
	y = temp;
}
// 例题3，指针作为函数参数，能够交换变量a，b的值
void example3(void)
{
	int a, b;
	int* pointer1, * pointer2;

	scanf("%d,%d", &a, &b);

	pointer1 = &a;
	pointer2 = &b;

	//if (a < b) swap(pointer1, pointer2);
	//if (a < b) swap2(pointer1, pointer2); //swap2函数编译不通过
	if (a < b) swap3(a, b);                 //能交换成功吗？

	printf("max = %d, min = %d\n", a, b);

	return 0;

}

//多个指针参数函数，实现三个数据的排序
void exchange(int* q1, int* q2, int* q3)
{
	if (*q1 < *q2) swap(q1, q2);
	if (*q1 < *q3) swap(q1, q3);
	if (*q2 < *q3) swap(q2, q3);
}


// 例题5，指针作为函数参数，实现三个数据排序
int example5(void)
{
	int a, b, c, * p1, * p2, * p3;
	
	printf("请输入三个整数：");
	scanf("%d%d%d",&a,&b,&c);

	p1 = &a, p2 = &b, p3 = &c;

	exchange(p1, p2, p3);	//调用exchange函数

	printf("a = %d, b = %d, c = %d\n",a, b, c);

	return 0;
}

//例题6，指向数组元素的指针，多种方式引用数组元素值
int example6(void)
{
	int a[10] = { 19,17,20,18,16,22,24,13,23,25 };

	int i, * p=a;
	
	//方法一：使用下标方式
	for (i = 0; i < 10; i++) {
		printf("%d ", a[i]);
	}
	printf("\n");

	//方法二：使用数组名+位置方式
	for (i = 0; i < 10; i++) {
		printf("%d ", *(a + i));
	}
	printf("\n");

	//方法三：使用地址加位置方式
	for (i = 0; i < 10; i++) {
		printf("%d ", *(p + i));
	}
	printf("\n");

	//方法四：使用地址后移方式
	for (p; p < a+10; p++) {
		printf("%d ", *p);
	}
	printf("\n");

	return 0;
}

//例题7，使用指针输入输入数组元素值
int example7(void)
{
	int* p, i, a[10];

	p = a;

	for (i = 0; i < 10; i++) {
		scanf("%d", p++);
	}

	for (i = 0; i < 10; i++,p++) { //这里有错
		printf("%d ", *p);
	}
	printf("\n");

	return 0;
}


//例题8，使用数组名作为函数参数
// 将数组a中n个整数反序存放
void inv(int x[], int n)
{
	int temp, i, j, m = (n - 1) / 2;
	
	for (i = 0; i <= m; i++) {
		j = n - 1 - i;
		temp = x[i];
		x[i] = x[j];
		x[j] = temp;
	}
	
	return;
}

int example8(void) 
{
	int i, a[10] = { 1,2,3,4,5,6,7,8,9,10 };

	printf("原始数据顺序:\n");
	for (i = 0; i < 10; i++) {
		printf("%d ", a[i]);
	}
	printf("\n");

	inv(a, 10);//调用反序函数

	printf("反序后数据顺序:\n");
	for (i = 0; i < 10; i++) {
		printf("%d ", a[i]);
	}
	printf("\n");

	return 0;
}

//例题9，选择法数组排序(使用函数)

void sort(int x[], int n)
{
	int i, j, k, t;

	for (i = 0; i < n - 1; i++) {
		k = i;
		for (j = i + 1; j < n; j++) {
			if (x[j] > x[k]) { k = j; } //查找最大值序号
		}
		if (k != i) {           //交换，将a[i] 与最大值交换
			t = x[i];
			x[i] = x[k];
			x[k] = t;
		}
	}
}

int example9(void)
{
	int* p, i, a[10];

	p = a;

	//输入10个整数
	printf("请输入10个整数：");
	for (i = 0; i < 10; i++) {
		scanf("%d", p++);
	}

	p = a;
	printf("排序前：");
	for (i = 0; i < 10; i++) {
		printf("%d ", *p);
		p++;
	}
	printf("\n");

	//排序
	p = a;
	sort(p, 10);

	//输出
	p = a;
	printf("排序后：");
	for (i = 0; i < 10; i++) {
		printf("%d ", *p);
		p++;
	}
	printf("\n");

	return 0;
}

int example10(void)
{
	char* string = "I love china!";

	printf("%s\n", string);

	return 0;
}

int example11(void)
{
	char a[] = "I am a boy.", b[20];
	int i;

	for (i = 0; *(a+i) != '\0'; i++) {
		*(b+i) = *(a+i);
	}
	*(b + i) = '\0';

	printf("string a is :%s", a);

	//使用下标法输出b字符串
	printf("string b is :");
	for (i = 0; b[i] != '\0'; i++) {
		printf("%c",  b[i]);
	}
	printf("\n");

	return 0;
}


int example12(void)
{
	char a[] = "I am a boy.", b[20],*p1,*p2;
	int i;
	p1 = a;
	p2 = b;

	for(;*p1!='\0';p1++,p2++) {
		*p2 = *p1;
	}
	*p2 = '\0';

	printf("string a is :%s", a);

	//使用下标法输出b字符串
	printf("string b is :");
	for (i = 0; b[i] != '\0'; i++) {
		printf("%c", b[i]);
	}
	printf("\n");

	return 0;
}

void copy_string(char* source, char* target)		
{
	for (; *source != '\0'; source++, target++) {
		*target = *source;
	}
	*target = '\0';
}

int example13(void)
{
	char a[] = "I am a teacher.";
	char b[] = "Your are a student.";
	char* p = b;
	printf("before copy,string a is %s\n string b is :%s\n",a, p);
	printf("\ncopy string a to string b\n");
	copy_string(a, p);
	printf("\nafter copy,string a is %s\n string b is :%s\n", a, p);

	return 0;

}

void link_string(char* arr1, char* arr2)
{
	for (; *arr1 != '\0'; arr1++); //找到target字符串结束位置
	for (; *arr2 != '\0'; arr2++, arr1++) {
		*arr1 = *arr2;
	}
	*arr1 = '\0';
}

int example14(void)
{
	char a[50] = "I am a teacher. ";
	char b[] = "You are a student.";
	char* p = b;
	printf("before link,string a is : %s\n string b is :%s\n", a, p);
	printf("\nlink string b to string a\n");
	link_string(a, p);
	printf("\nafter link,string a is : %s\n string b is :%s\n", a, p);
	return 0;
}

int example15(void)
{
	char *a = "I love China.";
	a = a + 7;
	printf("%s\n", a);
	
	return 0;
}



void voidpointer_example(void)
{
	
		//printf( "Hello World!\n");
		//example9();
		void* p;
		char data[4] = { 0x32,0x01,0x00,0x00 };

		p = data;

		printf("p vaule :0x%x\n", p);			//输出变量p的值

		//变量p指向的数据内容
		printf("char* :0x%x\n", *((char*)p));  //以char*方式引用p指向的数据，16进制显示
		printf("字符值 :%c\n", *((char*)p));   //以字符方式显示p指向的数据

		printf("int * :0x%x\n", *((int*)p));  //以int*方式引用p指向的数据，16进制显示
		printf("整数值 :%d\n", *((int*)p));   //以整数方式显示p指向的数据 = 1x255+3x16+2x1=305


		return 0;
	
}