#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<assert.h>
typedef struct Contact {
	char name[20];
	char phone[20];
}contact;
typedef struct ContactBook {
	int count;
	int cap;
	contact* data;
}ContactBook;
ContactBook* book;
void init()
{
	book = malloc(sizeof(ContactBook));
	book->cap = 1;book->count = 0;
	book->data = malloc(book->cap * sizeof(contact));
}
void ensure_capacity();
contact* grow();
void load_bin()
{
	FILE*pf=fopen("contacts.dat", "rb");
	if (pf == NULL) { printf("fopen失败,或许这玩意不存在,给你创建个,现在可正常用\n");return; }
	size_t r = 0;
	r=fread(&book->count, sizeof(int), 1, pf);
	if (r != 1) { book->count = 0;book->cap = 1;fclose(pf);return; }
	r=fread(&book->cap, sizeof(int), 1, pf);
	if (r != 1) { printf("未知错误,请重试,若多次失败联系工作人员,我们会尽快处理\n");fclose(pf);book->count = 0;book->cap = 1;return; }
	if (book->count > book->cap||book->count<0||book->cap<=0) { printf("格式可能不对\n");fclose(pf);book->count = 0;book->cap = 1;return; }
	contact* tem = grow();
	if (tem == NULL) { printf("realloc错误\n");fclose(pf);book->count = 0;book->cap = 1;return; }
	book->data = tem;
	r = fread(book->data, sizeof(contact), book->count, pf);
	if (r == book->count)
	{
		printf("读取数据成功\n");
	}
	else 
	{
		printf("字段可能被截断,读取错误,请重试,若多次失败联系工作人员,我们会尽快处理\n");fclose(pf);book->count = 0;book->cap = 1;return;
	}
	fclose(pf);
	pf = NULL;
}
void save_bin()
{
	FILE* pf = fopen("contacts.dat", "wb");
	if (pf == NULL) { printf("fopen失败\n");return; }
	fwrite(&book->count, sizeof(int), 1, pf);
	fwrite(&book->cap, sizeof(int), 1, pf);
	fwrite(book->data, sizeof(contact), book->count, pf);
	printf("写入数据成功\n");
	fclose(pf);
	pf = NULL;
}
contact* grow()
{
	return realloc(book->data, (book->cap) * sizeof(contact));
}
void ensure_capacity()
{
	while (book->count >= book->cap)
	{
		book->cap += 10;
		contact* tem = grow();
		if (tem == NULL) { printf("realloc错误\n");book->cap -=10;return; }
		book->data = tem;
	}
}
int find_index(char*c)
{
	for (int i = 0;i < book->count;i++)
	{
		if (strcmp(book->data[i].name, c) == 0 || strcmp(book->data[i].phone, c) == 0)return i;
	}
	return -1;
}
void print_book()
{
	for (int i = 0;i < book->count;i++)
	{	
		printf("%s  %s \n", book->data[i].name, book->data[i].phone);
	}
}
void add()
{
	ensure_capacity();
	printf("请输入他的名字\n");
	fgets(book->data[book->count].name, 20, stdin);book->data[book->count].name[strcspn(book->data[book->count].name, "\n")] = '\0';
	printf("请输入他的手机号\n");
	while (1)
	{
		fgets(book->data[book->count].phone, 20, stdin);
		book->data[book->count].phone[strcspn(book->data[book->count].phone, "\n")] = '\0';
		if (book->data[book->count].phone[0]!='\0'&& strspn(book->data[book->count].phone,"0123456789")==strlen("01234567890"))break;
		printf("输入非法\n");
	}
	book->count++;
	printf("已添加\n");
}
void remove_at(int index)
{
	if (index == -1)
	{
		printf("没找到\n");return;
	}
	for (int i = index;i < book->count-1;i++)
	{
		book->data[i] = book->data[i + 1];
	}
	book->count--;
}
void remove_menu()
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
		if (sscanf(c,"%d",&index)!=1 || index < 0 || index >= book->count) { printf("请输入正常值\n");return; }
		remove_at(index);
		break;
	case 2:
		printf("输入手机号或者名字\n");
		fgets(c, 20, stdin);
		c[strcspn(c, "\n")] = '\0';
		remove_at(find_index(c));
		break;
	}
}
void destroy()
{
	free(book->data);
	book->data = NULL;
	book->cap = 0;
	book->count = 0;
	free(book);
	book = NULL;
}
void fill_test_data(void)
{
	for (int i = 0;i < 1000;i++)
	{
		ensure_capacity();
		snprintf(book->data[book->count].name, 20, "user%04d", i);
		snprintf(book->data[book->count].phone, 20, "138%08d", i);
		book->count++;
	}
}
void check_test_data(void)
{
	if (book->count != 1000) { printf("count=%d\n", book->count); return; }
	char expername[20], experphone[20];
	int front = 1;
	for (int i = 0;i < 1000;i++)
	{
		snprintf(expername, 20, "user%04d", i);
		snprintf(experphone, 20, "138%08d", i);
		int r1=strcmp(book->data[i].name,expername);
		int r2=strcmp(book->data[i].phone,experphone);
		if (r1!=0 ||r2 != 0)front = 0;
	}
	if (front == 1)printf("是期望值\n");
	else printf("非期望值\n");
}
int main()
{
	init();
	load_bin();
	
	int n = 1;
	while (n)
	{
		print_book();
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
			add();
			break;
		case 2:
			remove_menu();
			break;
		case 0:
			/*save();*/
			save_bin();
			destroy();
			break;
		case 99:
			//测试
			///*fill_test_data();*/
			check_test_data();
			break;
		}
	}
	return 0;
}