# No.39｜C. Tee's Pooling

| 项 | 内容 |
| --- | --- |
| 题源 | 2024 暨南大学 ACM 程序设计新生赛（牛客 ID `97395`），<https://ac.nowcoder.com/acm/contest/97395/C> |
| 做题日期 | 2026-12-18（补做，非比赛当日；所有分钟记录向下取整） |
| 提交 | 1 次：32min 答案正确（无错提交） |
| 结果 | 一次 AC；中途 24min 担心 `double` 存不下最坏情况、询问 AI，最终仍用 `double` 通过 |

## 题目

> 题面逐字摘录自 [`04-题面库/2024/2024-题面.md`](../../04-题面库/2024/2024-题面.md)。

## Problem C. Tee's Pooling

**Time limit: 1 second · Memory limit: 512 MB**

对 $n\times m$ 矩阵 $A$ 做池化，输出 $(n-1)\times(m-1)$ 矩阵 $B$。两种操作：
- `Max`：$b_{i,j}=\max(a_{i,j},a_{i+1,j},a_{i,j+1},a_{i+1,j+1})$
- `Floor`：$b_{i,j}=\left\lfloor\dfrac{a_{i,j}+a_{i+1,j}+a_{i,j+1}+a_{i+1,j+1}}{4}\right\rfloor$

$2\le n,m\le 10^3$，$0\le a_{i,j}\le 10^9$。输入输出规模大。

## 提交记录

> 提交列表来自牛客比赛页「只看我的提交」；代码来自提交详情页 `<pre class="prettyprint">` 原文，**一字未改**。本页源码里另有题解的 `pre` 片段（`std::ios::sync_with_stdio(false)` 那一段），非提交代码，未收录。

### 提交1（运行ID 86016913，21:19:03，约 32min）答案正确

判题结果：答案正确。`Floor` 分支用 `double sum` 求和、`floor(sum/4)` 向下取整。

```c
#include <stdio.h>
#include <math.h>
#include <string.h>

int max(int a,int b) {
    int ret=a;
    if (b>a) {
        ret=b;
    }
    return ret;
}

int main(void) {
    int n,m;
    scanf("%d %d",&n,&m);
    
    int i,j;
    int a[n][m];
    for (i=0;i<n;i++) {
        for (j=0;j<m;j++) {
            scanf("%d",&a[i][j]);
        }
    }
    
    int s[10];
    scanf("%s",s);
    int b[n-1][m-1];
    if (strcmp(s,"Max")==0) {
        for (i=0;i<n-1;i++) {
            for (j=0;j<m-1;j++) {
                b[i][j]=max(max(a[i][j],a[i][j+1]),max(a[i+1][j],a[i+1][j+1]));
            }
        }
        for (i=0;i<n-1;i++) {
            for (j=0;j<m-1;j++) {
                printf("%d",b[i][j]);
                if (j<m-2) {
                    printf(" ");
                }
            }
            if (i<n-2) {
                printf("\n");
            }
        }
    } else {
        for (i=0;i<n-1;i++) {
            for (j=0;j<m-1;j++) {
                double sum=(double)a[i][j]+a[i][j+1]+a[i+1][j]+a[i+1][j+1];
                double temp=sum/4;
                b[i][j]=floor(temp);
            }
        }
        for (i=0;i<n-1;i++) {
            for (j=0;j<m-1;j++) {
                printf("%d",b[i][j]);
                if (j<m-2) {
                    printf(" ");
                }
            }
            if (i<n-2) {
                printf("\n");
            }
        }
    }
    
    return 0;
}
```

## 复盘

- **当时的担心（24min，询问 AI）**：怕 `double` 存不下最坏情况。实际核对：$a_{i,j}\le10^9$，4 个数之和最大 $4\times10^9$，而 `double` 53 位尾数可精确表示到 $9\times10^{15}$，**完全存得下**。这次担心是多余的，但没造成错误提交。
- **AC 后发现的更简写法**：4 个非负数求平均再向下取整，等价于整数除法 `(a[i][j]+a[i][j+1]+a[i+1][j]+a[i+1][j+1])/4`——C 的整数除法本身就是向零截断（对非负数即向下取整）。省掉 `math.h` 和 `floor`。
- **溢出提醒**：4 个 `int` 相加最大 $4\times10^9$ 会超过 `int`（$2.1\times10^9$），整数写法必须先把和提到 `long long`，或第一项强转 `(long long)a[i][j]+...`。
- **代价**：0 次错提交，无罚时；但 24min 的犹豫浪费了约 8 分钟思考时间。
