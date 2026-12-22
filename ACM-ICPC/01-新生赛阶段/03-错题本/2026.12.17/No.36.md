# No.36｜F. 校队造题的三分钟

| 项 | 内容 |
| --- | --- |
| 题源 | 2025 暨南大学 ACM 大学生程序设计新生赛（牛客 ID `124802`），<https://ac.nowcoder.com/acm/contest/124802/F> |
| 通过情况 | 提交 3 次（16:05 / 16:10 / 16:11），最后一次 Accepted |
| 做题日期 | 2026-12-17（补做） |
| 结果 | 1 次 Wrong Answer（3%）+ 1 次格式错误（78%），16:11 答案正确 |

## 题目

> 题面逐字摘录自 [`04-题面库/2025/2025-题面.md`](../../04-题面库/2025/2025-题面.md)（官方 PDF 逐字提取，LaTeX 保留原样）。

Input file: standard input
Output file: standard output
Time limit: $2 second$
Memory limit: $256 megabytes$
不建议在这题尝试使用 python 自带的大整数加法, 经测试会 TLE。
第一分钟, YXT 说要有简单题, 于是便出了一个 A + B Problem。
第二分钟, bnsczr 说要有模拟, 于是便将位数开到了 $2 \times 10^6$。
第三分钟, starheart 说要更加灵活, 于是便将加法映射到了字母上。
我们定义一个映射关系：”AC PROBLEM F” -> ”$01 2345678 9$”。形式化地说：”A”->”$0$”,
”C”->”$1$”, ”P”->”$2$”, ”R”->”$3$”, ”O”->”$4$”, ”B”->”$5$”, ”L”->”$6$”, ”E”->”$7$”, ”M”->”$8$”,
”F”->”$9$”。
例如：对于”MC”, 其对应的十进制数为”$81$”。
现在给出两个字符串 A, B, 你需要将它们映射到十进制后进行加法操作, 然后将结果再
次转化为字符串形式。
Input
每个测试点有多组测试数据。
对于每个测试点, 第一行一个正整数 T ($1 \leq T \leq 5 \times 10^4$), 表示数据组数。
对于每组数据, 第一行两个正整数 n($1 \leq n \leq 2 \times 10^6$), m($1 \leq m \leq 2 \times 10^6$), 分别表示字
符串 A, B 的长度。第二行一个长度为 n 的字符串 A, 第三行一个长度为 m 的字符串 B。
对于每个测试点, 数据保证字符串 A 的长度之和不超过 $2 \times 10^6$, 字符串 B 的长度之和不
超过 $2 \times 10^6$, 字符串 A, B 均不带有前导”A”, 字符串 A, B 中只包含”ACPROBLEMF”
这 $10$ 种字符。
Output
对于每组数据, 输出一行字符串 (不带前导”A”), 表示 A + B 的结果。
Example
**样例**（官方 PDF 双栏表格精确还原）

输入：
```
2
5 2
FORCE
MC
1 1
M
M
```

输出：
```
FORFM
CL
```

Note
对于第一组数据, ”FORCE” 对应 $94317$, ”MC” 对应 $81$, 相加以后结果为 $94398$,
转换为字符串为”FORFM”。
## 提交记录

> 提交数据来自牛客比赛页「只看我的提交」（用户 牛客626346193号），代码来自各提交详情页 `<pre class="prettyprint">` 原文，一字未改。

### 提交1（运行ID 86014537，2026-12-17 16:05:16）答案错误

判题结果：答案错误。字符串数组只开 `char a[50100]`（约 5×10⁴），而题目位数可到 $2\times10^6$，长串直接越界；通过率 3%。

```c
#include <stdio.h>
#include <string.h>

int to_num[256];
char to_char[256];
char a[50100];
char b[50100];
int c[50100];
int d[50100];
int sum[50100];
char r[50100];

void init_map(void) {
    to_num['A']=0; to_char[0]='A';
    to_num['C']=1; to_char[1]='C';
    to_num['P']=2; to_char[2]='P';
    to_num['R']=3; to_char[3]='R';
    to_num['O']=4; to_char[4]='O';
    to_num['B']=5; to_char[5]='B';
    to_num['L']=6; to_char[6]='L';
    to_num['E']=7; to_char[7]='E';
    to_num['M']=8; to_char[8]='M';
    to_num['F']=9; to_char[9]='F';
}

void reverse(int num[],int len) {
    int i;
    for (i=0;i<len/2;i++) {
        int t=num[i];
        num[i]=num[len-1-i];
        num[len-1-i]=t;
    }
}

int max(int a,int b) {
    int ret=a;
    if (b>a) {
        ret=b;
    }
    return ret;
}

int main(void) {
    // build map
    init_map();
    
    // input
    int t;
    int T;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        
        // initialize
        int i;
        int maxdigit;
        if (t>=1) {
        	for (i=0;i<maxdigit+1;i++) {
        		sum[i]=0;
                r[i]=0;
			}
		}
        
        // input
        int n,m;
        scanf("%d %d",&n,&m);
        
        scanf("%s",a);
        scanf("%s",b);
        
        // initialize
        int len_a=strlen(a);
        int len_b=strlen(b);
        
        // transfer
        for (i=0;i<len_a;i++) {
            c[i]=to_num[a[i]];
        }
        for (i=0;i<len_b;i++) {
            d[i]=to_num[b[i]];
        }
        
        // reverse
        reverse(c,len_a);
        reverse(d,len_b);
        
        maxdigit=max(len_a,len_b);
        
        // add
        for (i=0;i<maxdigit;i++) {
            sum[i]=c[i]+d[i];
        }
        
        for (i=0;i<maxdigit;i++) {
            while (sum[i]>=10) {
                sum[i]-=10;
                sum[i+1]++;
            }
        }
        
        if (sum[maxdigit]>0) {
            maxdigit++;
        }
        
        reverse(sum,maxdigit);
        
        // transfer
        for (i=0;i<maxdigit;i++) {
            r[i]=to_char[sum[i]];
        }
        
        // output
        printf("%s",r);
        if (t<n-1) {
        	printf("\n");
		}
    }
    
    return 0;
}
```
### 提交2（运行ID 86014561，2026-12-17 16:10:33）格式错误

判题结果：格式错误。把六个数组从 `50100` 扩到 `2000100`，并补上清零循环，数值已对（78%），但输出换行判断写成 `if(t<n-1)`——`t` 是测试组计数、`n` 是字符串长度，变量用错导致格式错误。

```c
#include <stdio.h>
#include <string.h>

int to_num[256];
char to_char[256];
char a[2000100];
char b[2000100];
int c[2000100];
int d[2000100];
int sum[2000100];
char r[2000100];

void init_map(void) {
    to_num['A']=0; to_char[0]='A';
    to_num['C']=1; to_char[1]='C';
    to_num['P']=2; to_char[2]='P';
    to_num['R']=3; to_char[3]='R';
    to_num['O']=4; to_char[4]='O';
    to_num['B']=5; to_char[5]='B';
    to_num['L']=6; to_char[6]='L';
    to_num['E']=7; to_char[7]='E';
    to_num['M']=8; to_char[8]='M';
    to_num['F']=9; to_char[9]='F';
}

void reverse(int num[],int len) {
    int i;
    for (i=0;i<len/2;i++) {
        int t=num[i];
        num[i]=num[len-1-i];
        num[len-1-i]=t;
    }
}

int max(int a,int b) {
    int ret=a;
    if (b>a) {
        ret=b;
    }
    return ret;
}

int main(void) {
    // build map
    init_map();
    
    // input
    int t;
    int T;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        
        // initialize
        int i;
        int maxdigit;
        if (t>=1) {
        	for (i=0;i<maxdigit+1;i++) {
                a[i]=0;
                b[i]=0;
                c[i]=0;
                d[i]=0;
        		sum[i]=0;
                r[i]=0;
			}
		}
        
        // input
        int n,m;
        scanf("%d %d",&n,&m);
        
        scanf("%s",a);
        scanf("%s",b);
        
        // initialize
        int len_a=strlen(a);
        int len_b=strlen(b);
        
        // transfer
        for (i=0;i<len_a;i++) {
            c[i]=to_num[a[i]];
        }
        for (i=0;i<len_b;i++) {
            d[i]=to_num[b[i]];
        }
        
        // reverse
        reverse(c,len_a);
        reverse(d,len_b);
        
        maxdigit=max(len_a,len_b);
        
        // add
        for (i=0;i<maxdigit;i++) {
            sum[i]=c[i]+d[i];
        }
        
        for (i=0;i<maxdigit;i++) {
            while (sum[i]>=10) {
                sum[i]-=10;
                sum[i+1]++;
            }
        }
        
        if (sum[maxdigit]>0) {
            maxdigit++;
        }
        
        reverse(sum,maxdigit);
        
        // transfer
        for (i=0;i<maxdigit;i++) {
            r[i]=to_char[sum[i]];
        }
        
        // output
        printf("%s",r);
        if (t<n-1) {
        	printf("\n");
		}
    }
    
    return 0;
}
```
### 提交3（运行ID 86014567，2026-12-17 16:11:58）答案正确

判题结果：答案正确。只改一行：`if(t<n-1)` → `if(t<T-1)`（T 是测试组数）。与提交2 的代码只差这一个字符级改动。

```c
#include <stdio.h>
#include <string.h>

int to_num[256];
char to_char[256];
char a[2000100];
char b[2000100];
int c[2000100];
int d[2000100];
int sum[2000100];
char r[2000100];

void init_map(void) {
    to_num['A']=0; to_char[0]='A';
    to_num['C']=1; to_char[1]='C';
    to_num['P']=2; to_char[2]='P';
    to_num['R']=3; to_char[3]='R';
    to_num['O']=4; to_char[4]='O';
    to_num['B']=5; to_char[5]='B';
    to_num['L']=6; to_char[6]='L';
    to_num['E']=7; to_char[7]='E';
    to_num['M']=8; to_char[8]='M';
    to_num['F']=9; to_char[9]='F';
}

void reverse(int num[],int len) {
    int i;
    for (i=0;i<len/2;i++) {
        int t=num[i];
        num[i]=num[len-1-i];
        num[len-1-i]=t;
    }
}

int max(int a,int b) {
    int ret=a;
    if (b>a) {
        ret=b;
    }
    return ret;
}

int main(void) {
    // build map
    init_map();
    
    // input
    int t;
    int T;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        
        // initialize
        int i;
        int maxdigit;
        if (t>=1) {
        	for (i=0;i<maxdigit+1;i++) {
                a[i]=0;
                b[i]=0;
                c[i]=0;
                d[i]=0;
        		sum[i]=0;
                r[i]=0;
			}
		}
        
        // input
        int n,m;
        scanf("%d %d",&n,&m);
        
        scanf("%s",a);
        scanf("%s",b);
        
        // initialize
        int len_a=strlen(a);
        int len_b=strlen(b);
        
        // transfer
        for (i=0;i<len_a;i++) {
            c[i]=to_num[a[i]];
        }
        for (i=0;i<len_b;i++) {
            d[i]=to_num[b[i]];
        }
        
        // reverse
        reverse(c,len_a);
        reverse(d,len_b);
        
        maxdigit=max(len_a,len_b);
        
        // add
        for (i=0;i<maxdigit;i++) {
            sum[i]=c[i]+d[i];
        }
        
        for (i=0;i<maxdigit;i++) {
            while (sum[i]>=10) {
                sum[i]-=10;
                sum[i+1]++;
            }
        }
        
        if (sum[maxdigit]>0) {
            maxdigit++;
        }
        
        reverse(sum,maxdigit);
        
        // transfer
        for (i=0;i<maxdigit;i++) {
            r[i]=to_char[sum[i]];
        }
        
        // output
        printf("%s",r);
        if (t<T-1) {
        	printf("\n");
		}
    }
    
    return 0;
}
```
## 复盘

- **错在哪（两个独立错误，靠代码 diff 确认）**：
  1. **数组长度不足**（提交1）：`char a[50100]` 等六个数组按 5×10⁴ 开，题目 n、m 最大 $2\times10^6$，输入长串时越界。改成 `[2000100]` 后数值通过率从 3% 升到 78%。
  2. **格式错误——循环变量用错**（提交2→3）：组间换行的判断写成 `if(t<n-1)`，其中 `t` 是当前测试组下标、`n` 是当前字符串 A 的长度，二者无关。应为 `if(t<T-1)`（`T` 是总组数）。这是唯一导致 78%→AC 的改动。
- **代价**：16:05 → 16:11，6 分钟收敛（数组扩容 5 分钟 + 改一个字符 1 分钟）；2 次错提交贡献 40 分钟罚时。
- **怎么避免**：
  1. 看到数据范围 $2\times10^6$，数组大小直接照上限 + 几个余量开，别按经验值开 5×10⁴。
  2. `T`（组数）、`t`（当前组）、`n/m`（串长）这类变量，写循环控制时用前先确认语义；格式错误（PE）优先扫一遍所有输出判断里的变量，不要动算法。
