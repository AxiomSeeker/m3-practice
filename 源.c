#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
void clean_input()
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}
typedef struct Contact {
	char name[20];
	char phone[20];
}contact;
typedef struct ContactBook {
	contact* data;
	int count;
	int cap;
}contactbook;
contactbook book;
contact* init(int cap)
{
	contact* data = malloc(cap*sizeof(contact));
	return data;
}
contact* grow(contact*p,int cap)
{
	return realloc(p, cap * sizeof(contact));
}
int find_index(char*c,contact* data,int count)
{
	for (int i = 0;i < count;i++)
	{
		if (strcmp((data + i)->name, c) == 0 || strcmp((data + i)->phone, c) == 0)return i;
	}
	return -1;
}
void print_book(contact*p,int count)
{
	for (int i = 0;i < count;i++)
	{
		printf("名:%s手机:%s \n", p[i].name, p[i].phone);
	}
}
void add(contact** data, int* count)
{
	if ((*count) >= book.cap)
	{
		book.cap *= 2;
		contact*tem=grow(*data, (book.cap));
		if (tem == NULL) { printf("realloc错误\n");book.cap /= 2;return; }
		*data = tem;
	}
	printf("请输入他的名字\n");
	fgets((*data + *count)->name, 20, stdin);(*data + *count)->name[strcspn((*data + *count)->name, "\n")] = '\0';
	printf("请输入他的手机号\n");
	while (1)
	{
		fgets((*data + *count)->phone, 20, stdin);
		(*data + *count)->phone[strcspn((*data + *count)->phone, "\n")] = '\0';
		if ((*data + *count)->phone[0]!='\0'&& strspn((*data + *count)->phone,"0123456789")==strlen("01234567890"))break;
		printf("输入非法\n");
	}
	(*count)++;
	printf("搞定,已添加\n");
}
void really_sub(contact* data,int index,int* count)
{
	if (index == -1)
	{
		printf("没找到\n");return;
	}
	for (int i = index;i < (*count)-1;i++)
	{
		data[i] = data[i + 1];
	}
	(*count)--;
}
void sub(contact* data, int* count)
{
	printf("通过什么方式去删除呢?1.通过你已知的序号(下标)  2.通过姓名或手机号");
	int n;char c[20];
	while (1)
	{
		fgets(c, 20, stdin);
		if (sscanf(c, "%d", &n) == 1)break;
		printf("输入个正常的\n");
	}
	switch (n)
	{
	case 1:
		printf("输入下标\n");
		int index = 0;fgets(c, 20, stdin);
		if (sscanf(c,"%d",&index)!=1 || index < 0 || index >= *count) { printf("请输入正常值\n");return; }
		really_sub(data, index, count);
		break;
	case 2:
		printf("输入手机号或者名字\n");
		fgets(c, 20, stdin);
		c[strcspn(c, "\n")] = '\0';
		really_sub(data,find_index(c,data,*count),count);
		break;
	}
}
void destroy()
{
	free(book.data);
	book.data = NULL;
	book.cap = 0;
	book.count = 0;
}
int main()
{
	book.cap = 1;
	book.data=init(book.cap);
	book.count = 0;
	int n = 1;
	while (n)
	{
		print_book(book.data, book.count);
		while (1)
		{
			printf("1.添加,2.删除,0.退出\n");char c[10];
			fgets(c, 10, stdin);
			if (sscanf(c, "%d", &n) == 1)break;
			printf("输入个正常的\n");
		}
		switch (n)
		{
		case 1:
			add(&book.data, &book.count);
			break;
		case 2:
			sub(book.data, &book.count);
			break;
		case 0:
			destroy();
			break;
		}
	}
	return 0;
}