/*
栈、队列（数组模拟）
一行一个只由 ()[]{} 组成的字符串（长度 ≤ 1e5），判断括号是否配对，配对输出 YES，否则输出 NO。
样例一：
输入：
{[()]}
输出：
YES
样例二：
输入：
([)]
输出：
NO
*/

#include <stdio.h>

int main(void) {
	char s[100001];
	char st[100001];
	scanf("%s",s);
	
	int top=0,ok=1;
	int i;
	for (i=0;s[i]!='\0';i++) {
		char c=s[i];
		
		if (c=='('||c=='['||c=='{') {
			st[top]=c;
			top++;
		} else {
			if (top==0) {
				ok=0;
				break;
			}
			
			char l=st[top-1];
			int ismatch=(l=='('&&c==')')||
						(l=='['&&c==']')||
						(l=='{'&&c=='}');
			if (ismatch==0) {
				ok=0;
				break;
			}
			
			top--;
		}
	}
	
	if (top!=0) {
		ok=0;
	}
	
	if (ok==1) {
		printf("YES");
	} else {
		printf("NO");
	}
	
	return 0;
}