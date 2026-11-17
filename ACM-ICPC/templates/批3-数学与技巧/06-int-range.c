/*
整数边界与类型（int / long long）
一行一个整数 n（0 ≤ n ≤ 20），输出 n!。
样例：
输入：
13
输出：
6227020800
*/

#include <stdio.h>

long long f(int n) {
	long long ret;
	if (n==0) {
		ret=1;
	} else {
		ret=n*f(n-1);
	}
	return ret;
}

int main(void) {
	int n;
	scanf("%d",&n);
	printf("%lld",f(n));
	
	return 0;
}