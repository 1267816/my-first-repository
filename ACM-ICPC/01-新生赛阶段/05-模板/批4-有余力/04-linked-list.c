/*
链表（动态增删）
一行若干个整数，以 -1 结束（-1 不算数据，个数 ≤ 1e5）。
用链表存下来，然后按与输入相反的顺序输出，数字之间用一个空格分隔。
样例：
输入：
1 2 3 -1
输出：
3 2 1
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
	int val;
	struct Node *next;
} Node;

int main(void) {
	Node *head=NULL;
	int x;
	
	// 逐个读入，遇到-1停止，-1不存
	while (scanf("%d",&x)==1&&x!=-1) {
		Node *p=(Node*)malloc(sizeof(Node));
		p->val=x;
		p->next=head; // 头插，新节点指向旧的头
		head=p; // 头指针指向新节点
	}
	
	// 链表里已是逆序，顺序遍历输出
	for (Node *p=head;p!=NULL;p=p->next) {
		printf("%d",p->val);
		if ((p->next)!=NULL) {
			printf(" ");
		}
	}
	printf("\n");
	
	// 释放内存
	while (head!=NULL) {
		Node *t=head;
		head=head->next; // 先重定向，再释放
		free(t);
	}
	
	return 0;
}