# No.44｜E. Moxin的零花钱

| 项 | 内容 |
| --- | --- |
| 题源 | 2023 暨南大学 ACM 程序设计新生赛（牛客 ID `68889`），<https://ac.nowcoder.com/acm/contest/68889/E> |
| 做题日期 | 2026-12-19 补做（第 2 天；分钟从 12min 基准起算，同 2024/2025 口径） |
| 提交 | 1 次：约 +28min 答案正确（无错提交；+24min 时发现输入就越界） |
| 结果 | 一次 AC；开赛前曾决定「知道思路但不看资料」独立做，中途输入越界卡住 |

## 题目

> 题面逐字摘录自 [`04-题面库/2023/2023-题面.md`](../../04-题面库/2023/2023-题面.md)。

## Problem E. Moxin的零花钱

$n$ 行 $m$ 列柜子，$a_{ij}$ 为第 $i$ 行第 $j$ 列的零花钱。$q$ 次询问某矩形区域的零花钱总和。$n,m\le 10^3$，$0\le a_{ij}\le 10^9$。

## 提交记录

> 提交列表来自牛客比赛页「只看我的提交」；代码来自提交详情页 `<pre class="prettyprint">` 原文，**一字未改**。

### 提交1（运行ID 86027889，09:20:31，约 +28min）答案正确

判题结果：答案正确。二维前缀和 `sum[i][j]` 含边界处理（`i-1/j-1` 各自判 0），查询用容斥 `S[c][d]-S[c][b-1]-S[a-1][d]+S[a-1][b-1]`。注意 `long long`（a≤1e9，累加爆 int）。

```c
#include <stdio.h>

int main(void) {
    int n,m;
    scanf("%d %d",&n,&m);
    
    int i,j;
    long long x;
    long long sum[n][m];
    for (i=0;i<n;i++) {
        for (j=0;j<m;j++) {
            sum[i][j]=0;
        }
    }
    for (i=0;i<n;i++) {
        for (j=0;j<m;j++) {
            scanf("%lld",&x);
            long long temp1,temp2,temp3;
            if (i-1>=0) {
                temp1=sum[i-1][j];
            } else {
                temp1=0;
            }
            if (j-1>=0) {
                temp2=sum[i][j-1];
            } else {
                temp2=0;
            }
            if (i>=1&&j>=1) {
                temp3=sum[i-1][j-1];
            } else {
                temp3=0;
            }
            sum[i][j]=temp1+temp2-temp3+(long long)x;
        }
    }
    
    int q;
    scanf("%d",&q);
    int t;
    int a,b,c,d;
    for (t=0;t<q;t++) {
        scanf("%d %d %d %d",&a,&b,&c,&d);
        long long part1,part2,part3,part4;
        part1=sum[c-1][d-1];
        if (b>=2) {
            part2=sum[c-1][b-2];
        } else {
            part2=0;
        }
        if (a>=2) {
            part3=sum[a-2][d-1];
        } else {
            part3=0;
        }
        if (a>=2&&b>=2) {
            part4=sum[a-2][b-2];
        } else {
            part4=0;
        }
        long long result=part1-part2-part3+part4;
        printf("%lld",result);
        if (t<q-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```

## 复盘

- **+24min 的越界在哪**：`sum[i][j]` 用 VLA 且逐格手算前缀，边界 `i-1`/`j-1`/`i-2` 都要判；漏掉任一处读到负下标即越界。这次在读入阶段就发现并修好，没产生错提交。
- **更稳的写法**：开 `(n+1)×(m+1)`、下标从 1 起，第 0 行/列全 0，就无需任何 `if` 判边界——`s[i][j]=s[i-1][j]+s[i][j-1]-s[i-1][j-1]+a[i][j]`，查询 `s[c][d]-s[a-1][d]-s[c][b-1]+s[a-1][b-1]`。初稿 T10 是这个写法。
- **类型**：`a≤1e9`、$10^6$ 格累加可达 $10^{15}$，`long long` + `%lld` 必须全程。
- **现场决策正确**：明知思路仍独立写，卡住就修，28min 拿下——比翻模板慢，但验证了自己能写对二维前缀和。
