# No.30｜P1303 A*B Problem（高精度乘法）

| 项 | 内容 |
| --- | --- |
| 题源 | 洛谷 P1303 A*B Problem，<https://www.luogu.com.cn/problem/P1303> |
| 通过情况 | 提交 5 次，第 5 次 Accepted（100 分） |
| 做题日期 | 2026-12-15 |
| 结果 | 4 次 Unaccepted（0/20/40/40 分），19:46 答案正确 |

## 题目

> 洛谷 P1303 A*B Problem｜时间 1.00s｜内存 125.00MB｜难度：普及−｜<https://www.luogu.com.cn/problem/P1303>

### 题目描述

高精度乘法模板题。给出两个非负整数，求它们的乘积。

### 输入格式

输入共两行，每行一个非负整数。

### 输出格式

输出一个非负整数表示乘积。

### 输入输出样例

输入 #1
```
1
2
```
输出 #1
```
2
```

### 说明/提示

每个非负整数不超过 10^2000（即最长约 2000 位）。

## 提交记录

### 提交1（R315574750，2026-12-15 19:29:15）

判题结果：Unaccepted，0 分。5 点全 WA（`Too short`、读 2 期望 7 等）。

```c
#include <stdio.h>
#include <string.h>

void reverse(int n[],int len) {
    int i;
    for (i=0;i<len/2;i++) {
        int t=n[i];
        n[i]=n[len-1-i];
        n[len-1-i]=t;
    }
}

int main(void) {
    int a[3000]={0};
    int b[3000]={0};
    int product[6000]={0};

    char t1[3000];
    char t2[3000];

    scanf("%s",t1);
    scanf("%s",t2);

    int adigit=strlen(t1);
    int bdigit=strlen(t2);
    int i,j;

    for (i=0;i<adigit;i++) {
        a[i]=(int)(t1[i]-'0');
    }
    for (i=0;i<bdigit;i++) {
        b[i]=(int)(t2[i]-'0');
    }

    reverse(a,adigit);
    reverse(b,bdigit);

    for (i=0;i<adigit;i++) {
        for (j=0;j<bdigit;j++) {
            product[i+j]=a[i]*b[j];   // 错误：覆盖，应为 +=
        }
    }

    for (i=0;i<6000;i++) {
        while (product[i]>=10) {      // 错误：逐个减 1，太慢
            product[i]-=10;
            product[i+1]++;
        }
    }

    int maxdigit=0;                   // 错误：初值 0 且方向错
    while (product[maxdigit]>0) {
        maxdigit++;
    }
    
    reverse(product,maxdigit);

    for (i=0;i<maxdigit;i++) {
        printf("%d",product[i]);
    }

    return 0;
}
```

### 提交2（R315576517，2026-12-15 19:36:16）

判题结果：Unaccepted，20 分。1 WA、2 TLE、1 RE。修复了 `=`→`+=`，但进位仍逐个减、maxdigit 从 10 往下减（越界 RE）。关键片段：

```c
    for (i=0;i<adigit;i++) {
        for (j=0;j<bdigit;j++) {
            product[i+j]+=a[i]*b[j];   // 正确：改为累加
        }
    }
    ...
    int maxdigit=10;                   // 错误：从 10 往下找 0
    while (product[maxdigit]==0) {
        maxdigit--;                    // 低位置全 0 时越界 → RE
    }
```

### 提交3（R315576613，2026-12-15 19:36:37）

判题结果：Unaccepted，40 分。0 WA、2 TLE、1 RE。maxdigit 初值改成 6000（越界更严重）：

```c
    int maxdigit=6000;                 // 错误：数组越界 → RE
    while (product[maxdigit]==0) {
        maxdigit--;
    }
```

### 提交4（R315578202，2026-12-15 19:43:00）

判题结果：Unaccepted，40 分。1 WA、2 TLE、0 RE。maxdigit 改为扫描时记录最后一个非零位——方向对了，但进位仍逐个减导致 TLE：

```c
	int maxdigit;
    for (i=0;i<adigit*bdigit+10;i++) {
        while (product[i]>=10) {
            product[i]-=10;            // 错误：逐个减，大数 TLE
            product[i+1]++;
        }
        if (product[i]>0) {
        	maxdigit=i+1;               // 正确：记录最高非零位
		}
    }
```

### 提交5（R315579192，2026-12-15 19:46:00）Accepted

判题结果：Accepted，100 分，全过。两处关键修正：进位改 `/10`+`%10` 一次完成；maxdigit 初值 1。

```c
	int maxdigit=1;
    for (i=0;i<adigit+bdigit+10;i++) {
        while (product[i]>=10) {
            product[i+1]+=product[i]/10;   // 正确：一次算进位
            product[i]%=10;
        }
        if (product[i]>0) {
        	maxdigit=i+1;                   // 正确：最高非零位+1
		}
    }
    reverse(product,maxdigit);
    for (i=0;i<maxdigit;i++) {
        printf("%d",product[i]);
    }
```

## 复盘

- **错在哪**：三处独立错误，四次提交逐个修。
1. **乘法累加写成覆盖**（提交1）：`product[i+j] = a[i]*b[j]` 每对位都覆盖前一结果，正确是 `+=`。这个直接导致全 WA（提交2 改对）。
2. **进位逐个减 1**（提交1–4 一直在）：`while (product[i]>=10) { product[i]-=10; product[i+1]++; }` 当某位累加上万时循环上万次，长数位 TLE。正确用 `product[i+1]+=product[i]/10; product[i]%=10;` 一次完成（提交5 改对）。
3. **maxdigit 定位越界**（提交1–3）：提交1 `maxdigit=0` 后 `while(product[0]>0) maxdigit++` 从低位往上数，逻辑与"最高位"无关；提交2 从 10 往下减、提交3 从 6000 往下减，低位置全 0 或数组外都会越界 → RE。正确是扫描所有位、用 `if(product[i]>0) maxdigit=i+1` 记录最后一个非零位，初值 1（提交4 方向对、提交5 定稿）。
- **代价**：17 分钟（19:29 → 19:46），5 次提交，分数 0→20→40→40→100。
- **怎么避免**：
1. 高精度乘法两铁律：`product[i+j] += a[i]*b[j]`（累加不是覆盖）、进位 `t/10` 与 `t%10` 一次算完，别用 `while(--)`。
2. 结果最高位用"扫描记录最后非零位"，初值给 1（保证至少输出一位，含 0×x=0 的情况），绝不从数组末端往下摸 0。
3. 高精度模板提前背熟并默写验证：`reverse` 两个因数 → 双重循环累加 → 逐位进位 → 去前导零 → 反转输出。这是模板题，不该现场试错 4 次。
