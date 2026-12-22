/*
递归与递推（阶乘、斐波那契、汉诺塔）
一行一个整数 n（1 ≤ n ≤ 10）表示汉诺塔的层数，三根柱子记为 a、b、c，全部要从 a 移到 c。
第一行输出最少步数，接下来每行输出一步，格式为 源柱->目标柱。
样例（n = 2）：
输出：
3
a->b
a->c
b->c
*/

#include <stdio.h>

void move(char x,char y) {
	printf("%c->%c\n",x,y);
}

void hidden_hanoi(int n,char x,char y,char z,int *pcnt) {
	// 将n个盘从x座借助y座移到z座
	if (n==1) {
		(*pcnt)++;
	} else {
		hidden_hanoi(n-1,x,z,y,pcnt);
		(*pcnt)++;
		hidden_hanoi(n-1,y,x,z,pcnt);
	}
}

void hanoi(int n,char x,char y,char z) {
	// 将n个盘从x座借助y座移到z座
	if (n==1) {
		move(x,z);
	} else {
		hanoi(n-1,x,z,y);
		move(x,z);
		hanoi(n-1,y,x,z);
	}
}

int main(void) {
	int cnt=0;
	int n;
	scanf("%d",&n);
	hidden_hanoi(n,'a','b','c',&cnt);
	printf("%d\n",cnt);
	hanoi(n,'a','b','c');
	return 0;
}