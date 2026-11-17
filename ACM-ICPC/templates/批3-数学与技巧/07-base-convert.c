/*
进制转换
一行一个非负整数 n（0 ≤ n ≤ 2^31 - 1），输出它的二进制表示（不带前导零，n = 0 输出 0）。
样例：
输入：
10
输出：
1010
*/

#include <stdio.h>

int main(void) {
	int n;
	scanf("%d",&n);
	
	if (n==0) {
		printf("0");
	}
	
	int a[31];
	int i=0,j;
	for (i=0;i<31;i++) {
		a[i]=-1;
	}
	
	i=0;
	while (n>0) {
		a[i]=n%2;
		n/=2;
		i++;
	}
	
	for (j=0;j<31;j++) {
		if (a[j]==-1) {
			break;
		}
	}
	
	for (i=j-1;i>=0;i--) {
		printf("%d",a[i]);
	}
	
	return 0;
}