# No.40｜D. Tee's Reverse

| 项 | 内容 |
| --- | --- |
| 题源 | 2024 暨南大学 ACM 程序设计新生赛（牛客 ID `97395`），<https://ac.nowcoder.com/acm/contest/97395/D> |
| 做题日期 | 2026-12-18（补做，非比赛当日；所有分钟记录向下取整） |
| 提交 | 3 次：54min WA（52%）→ 1h2min WA（52%，同测试点）→ 1h8min 答案正确 |
| 结果 | 2 次 Wrong Answer 后 AC |

## 题目

> 题面逐字摘录自 [`04-题面库/2024/2024-题面.md`](../../04-题面库/2024/2024-题面.md)。

## Problem D. Tee's Reverse

**Time limit: 1 second · Memory limit: 512 MB**

给定字符串 $S$（含大小写字母与数字 $0$–$9$），$T$ 为 $S$ 每位「翻转」后的串：大小写互换、数字 $0\sim9\to9\sim0$。构造无限串 $G=STSTST\cdots$，$G$ 下标从 $1$ 开始。输入长度 $n$ 的数列 $a$，输出 $G_{a_1},G_{a_2},\cdots,G_{a_n}$。

$m=|S|\le10^5$，$n\le10^5$，$1\le a_i\le10^9$。

样例：$S=\texttt{DefineINF1e18}$，$a=(2,9,36,15,20)$ → `e F 1 E i`。

## 提交记录

> 提交列表来自牛客比赛页「只看我的提交」；代码来自每个提交详情页 `<pre class="prettyprint">` 原文，**一字未改**。

### 提交1（运行ID 86017058，21:41:36，约 54min）答案错误，测试点通过率 52%

判题结果：答案错误（52%）。数组用 VLA（`s[2*m+10]`、`t[m+10]`、`a[n]`、`g[n+1]`）。真正 bug：`a[i]%=(2*length)` 后若为 $0$，访问 `s[a[i]-1]=s[-1]` 越界。

```c
#include <stdio.h>
#include <string.h>

char transfer[256];

void init_map(void) {
    int i;
    for (i=0;i<=25;i++) {
        transfer['a'+i]='A'+i;
        transfer['A'+i]='a'+i;
    }
    for (i=0;i<=9;i++) {
        transfer['0'+i]='9'-i;
    }
}

int main(void) {
    // initialize
    init_map();
    
    // input
    int m;
    scanf("%d",&m);
    
    char s[2*m+10];
    scanf("%s",s);
    
    int n;
    scanf("%d",&n);
    
    int i;
    int a[n];
    for (i=0;i<n;i++) {
        scanf("%d",&a[i]);
    }
    
    // transfer
    int length=strlen(s);
    char t[m+10];
    for (i=0;i<length;i++) {
        t[i]=transfer[s[i]];
    }
    t[i]='\0';
    strcat(s,t);
    
    // calculate
    char g[n+1];
    for (i=0;i<n;i++) {
        a[i]%=(2*length);
        g[i]=s[a[i]-1];
    }
    g[n]='\0';
    
    // output
    for (i=0;i<n;i++) {
        printf("%c",g[i]);
        if (i<n-1) {
            printf(" ");
        }
    }
    
    return 0;
}
```

### 提交2（运行ID 86017113，21:49:38，约 1h2min）答案错误，测试点通过率 52%（同上）

判题结果：答案错误，通过率与提交1 完全相同。这次只把 VLA 全改成固定大数组（`s[220000]`、`t/a/g[105000]`），**没动真正的 bug**——`a[i]==0` 时 `s[-1]` 仍越界。这就是你说的「没有正确修改」。

```c
#include <stdio.h>
#include <string.h>

char transfer[256];

void init_map(void) {
    int i;
    for (i=0;i<=25;i++) {
        transfer['a'+i]='A'+i;
        transfer['A'+i]='a'+i;
    }
    for (i=0;i<=9;i++) {
        transfer['0'+i]='9'-i;
    }
}

int main(void) {
    // initialize
    init_map();
    
    // input
    int m;
    scanf("%d",&m);
    
    char s[220000];
    scanf("%s",s);
    
    int n;
    scanf("%d",&n);
    
    int i;
    int a[105000];
    for (i=0;i<n;i++) {
        scanf("%d",&a[i]);
    }
    
    // transfer
    int length=strlen(s);
    char t[105000];
    for (i=0;i<length;i++) {
        t[i]=transfer[s[i]];
    }
    t[i]='\0';
    strcat(s,t);
    
    // calculate
    char g[105000];
    for (i=0;i<n;i++) {
        a[i]%=(2*length);
        g[i]=s[a[i]-1];
    }
    g[n]='\0';
    
    // output
    for (i=0;i<n;i++) {
        printf("%c",g[i]);
        if (i<n-1) {
            printf(" ");
        }
    }
    
    return 0;
}
```

### 提交3（运行ID 86017143，21:55:55，约 1h8min）答案正确

判题结果：答案正确。与提交2 唯一差异：取模后 `a[i]==0` 时补回 $2\times\text{length}$，让 `s[a[i]-1]` 落到周期末位而非 `s[-1]`。

```c
#include <stdio.h>
#include <string.h>

char transfer[256];

void init_map(void) {
    int i;
    for (i=0;i<=25;i++) {
        transfer['a'+i]='A'+i;
        transfer['A'+i]='a'+i;
    }
    for (i=0;i<=9;i++) {
        transfer['0'+i]='9'-i;
    }
}

int main(void) {
    // initialize
    init_map();
    
    // input
    int m;
    scanf("%d",&m);
    
    char s[220000];
    scanf("%s",s);
    
    int n;
    scanf("%d",&n);
    
    int i;
    int a[105000];
    for (i=0;i<n;i++) {
        scanf("%d",&a[i]);
    }
    
    // transfer
    int length=strlen(s);
    char t[105000];
    for (i=0;i<length;i++) {
        t[i]=transfer[s[i]];
    }
    t[i]='\0';
    strcat(s,t);
    
    // calculate
    char g[105000];
    for (i=0;i<n;i++) {
        a[i]%=(2*length);
        if(a[i]==0) {
            a[i]+=(2*length);
        }
        g[i]=s[a[i]-1];
    }
    g[n]='\0';
    
    // output
    for (i=0;i<n;i++) {
        printf("%c",g[i]);
        if (i<n-1) {
            printf(" ");
        }
    }
    
    return 0;
}
```

## 复盘

- **错在哪**：下标从 $1$ 开始，但 `a[i] %= (2*length)` 得到 $0$ 时没映射回周期末位，直接访问 `s[a[i]-1] = s[-1]`——数组负下标越界。$a_i$ 恰好是 $2|S|$ 倍数时触发，样例没覆盖到，所以通过率卡在 52%。
- **第二次为什么没改对**：把 VLA 换成固定大数组是「看起来像越界」的错误猜测，真实 bug 在取模为 0 的边界，与数组大小无关。改完通过率一模一样，是明确的信号——**方向错了，别在同一猜测上继续**。
- **正确修法**：取模后若为 0，加回模数：`if (r==0) r+=2*length;`（等价于把 0 号位映射到第 $2|S|$ 位）。通用写法 `r = (a[i]-1) % (2*length)` 直接按 0-based 取模，更不易错。
- **代价**：54min → 1h8min，卡 14 分钟，2 次错提交 = 40 分钟罚时。
- **怎么避免**：凡「1-based 下标 + 取模」，立刻自问「余数可能是 0 吗？0 对应哪个位置？」；用 `idx = (x-1) % L` 的 0-based 形式从源头规避。
