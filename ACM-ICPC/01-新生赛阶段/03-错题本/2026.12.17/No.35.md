# No.35｜K. 新春灯火危机 (Episode 1)

| 项 | 内容 |
| --- | --- |
| 题源 | 2025 暨南大学 ACM 大学生程序设计新生赛（牛客 ID `124802`），<https://ac.nowcoder.com/acm/contest/124802/K> |
| 通过情况 | 提交 3 次（13:56 / 13:59 / 14:11），最后一次 Accepted |
| 做题日期 | 2026-12-17（补做） |
| 结果 | 1 次运行超时 + 1 次 Wrong Answer，14:11 答案正确 |

## 题目

> 题面逐字摘录自 [`04-题面库/2025/2025-题面.md`](../../04-题面库/2025/2025-题面.md)（官方 PDF 逐字提取，LaTeX 保留原样）。

Input file: standard input
Output file: standard output
Time limit: $1 second$
Memory limit: $256 megabytes$
海灯节上, 璃月的人们正在紧锣密鼓地布置璃月港。身为旅行者的你正如往常一样走在
璃月的街道上。在经过往生堂时, 你感觉里面的灯光非常暗。抱着好奇的心理, 你走进了
往生堂。
进去后, 你发现: 胡桃正为着几个灯笼发难。听胡桃说, 她新买的灯笼中有几个灯笼坏了。
你安慰胡桃说: 没事, 即使有些灯笼是坏的, 只要亮着的灯笼分布合理, 依然非常好看。胡
桃问道: 那我怎么样才能知道亮着的灯笼分布合不合理呢？你思考了片刻, 说到: 我们可
以用均衡度来表示灯笼的分布, 具体的, 定义亮着的灯笼的均衡度为左边没亮着的灯笼的
数量减去右边没亮着的灯笼的数量, 一行灯笼的均衡度是所有亮着的灯笼的均衡度之和。
即使知道了均衡度的定义, 胡桃对着一长串的灯笼依然不知所措, 她需要你的帮助, 求出
这一串灯笼的均衡度。
Input
第一行一个整数 n($1 \leq n \leq 2 \times 10^5$), 表示灯笼串的长度。
接下来一行长度为 n 的灯笼串, 若 $s_i = 0$, 表面 i 号位置上的灯笼是暗的, 反之灯笼是亮
的。
Output
一个整数, 表示灯笼串的均衡度。
Example
**样例**（官方 PDF 双栏表格精确还原）

输入：
```
6
011010
```

输出：
```
-1
```

Note
对于第一个 $1$ 的位置, 其均衡度为 $1$ - $2$ = -$1$; 对于第二个 $1$ 的位置, 其均衡度
为 $1$ - $2$ = -$1$; 对于第三个 $1$ 的位置, 其均衡度为 $2$ - $1 = 1$; 因此总均衡度为
−$1$ + −$1 + 1$ = −$1$。
## 提交记录

> 提交数据来自牛客比赛页「只看我的提交」（用户 牛客626346193号），代码来自各提交详情页 `<pre class="prettyprint">` 原文，一字未改。

### 提交1（运行ID 86013842，2026-12-17 13:56:04）运行超时

判题结果：运行超时。O(n²) 做法：对每个 i 从 0 到 i 重数一遍暗灯数量。n 到 2×10⁵ 时必然超时。

```c
#include <stdio.h>

int main(void) {
    
    // input
    int n;
    scanf("%d",&n);
    
    int i,j;
    int lantern[n];
    int sum[n];// sum[k]��ʾ0��kû���ŵ���������
    
    // input
    for (i=0;i<n;i++) {
        scanf("%1d",&lantern[i]);
    }
    
    int degree[n];// n�ľ����
    
    // initialize
    for (i=0;i<n;i++) {
        sum[i]=0;
        degree[i]=0;
    }
    
    // calculate
    for (i=0;i<n;i++) {
        for (j=0;j<=i;j++) {
            if (lantern[j]==0) {
                sum[i]++;
            }
        }
    }
    
//     // test
//     for (i=0;i<n;i++) {
//         printf("%d ",sum[i]);
//     }
    
    for (i=0;i<n;i++) {
        if (lantern[i]==1) {
            degree[i]=sum[i]-(sum[n-1]-sum[i]);
        }
    }
    
    int result=0;
    for (i=0;i<n;i++) {
        result+=degree[i];
    }
    
    // output
    printf("%d",result);
    
    return 0;
}
```
### 提交2（运行ID 86013852，2026-12-17 13:59:42）答案错误

判题结果：答案错误。改成前缀和 `sum[i]=sum[i-1]+(lantern[i]==0)`，复杂度降到 O(n)。但 `degree[i]=sum[i]-(sum[n-1]-sum[i])` 用 int 存累加量，且这个式子本身也还没化简对。

```c
#include <stdio.h>

int main(void) {
    
    // input
    int n;
    scanf("%d",&n);
    
    int i,j;
    int lantern[n];
    int sum[n];// sum[k]��ʾ0��kû���ŵ���������
    
    // input
    for (i=0;i<n;i++) {
        scanf("%1d",&lantern[i]);
    }
    
    int degree[n];// n�ľ����
    
    // initialize
    for (i=0;i<n;i++) {
        sum[i]=0;
        degree[i]=0;
    }
    
    // calculate
    if (lantern[0]==0) {
        sum[0]=1;
    } else {
        sum[0]=0;
    }
    
    for (i=1;i<n;i++) {
        sum[i]=sum[i-1];
        if (lantern[i]==0) {
            sum[i]++;
        }
    }
    
//     // test
//     for (i=0;i<n;i++) {
//         printf("%d ",sum[i]);
//     }
    
    for (i=0;i<n;i++) {
        if (lantern[i]==1) {
            degree[i]=sum[i]-(sum[n-1]-sum[i]);
        }
    }
    
    int result=0;
    for (i=0;i<n;i++) {
        result+=degree[i];
    }
    
    // output
    printf("%d",result);
    
    return 0;
}
```
### 提交3（运行ID 86013883，2026-12-17 14:11:17）答案正确

判题结果：答案正确。式子化简为 `degree[i]=2*sum[i]-sum[n-1]`；`int result=0` 改 `long long result=0`，累加改 `result+=(long long)degree[i]`，输出改 `%lld`。这就是「居然真的是因为没有开 long long」。

```c
#include <stdio.h>

int main(void) {
    
    // input
    int n;
    scanf("%d",&n);
    
    int i;
    int lantern[n];
    int sum[n];// sum[k]��ʾ0��kû���ŵ���������
    
    // input
    for (i=0;i<n;i++) {
        scanf("%1d",&lantern[i]);
    }
    
    int degree[n];// n�ľ����
    
    // initialize
    for (i=0;i<n;i++) {
        sum[i]=0;
        degree[i]=0;
    }
    
    // calculate
    if (lantern[0]==0) {
        sum[0]=1;
    } else {
        sum[0]=0;
    }
    
    for (i=1;i<n;i++) {
        sum[i]=sum[i-1];
        if (lantern[i]==0) {
            sum[i]++;
        }
    }
    
//     // test
//     for (i=0;i<n;i++) {
//         printf("%d ",sum[i]);
//     }
//     printf("\n");
    
    for (i=0;i<n;i++) {
        if (lantern[i]==1) {
            degree[i]=2*sum[i]-sum[n-1];
        }
    }
    
//     // test2
//     for (i=0;i<n;i++) {
//         printf("%d ",degree[i]);
//     }
//     printf("\n");
    
    // result
    long long result=0;
    for (i=0;i<n;i++) {
        result+=(long long)degree[i];
    }
    
    // output
    printf("%lld",result);
    
    return 0;
}
```
## 复盘

- **错在哪（两个独立错误）**：
  1. **复杂度**（提交1）：`for(i) for(j<=i)` 数暗灯，O(n²)；n 到 $2\times10^5$ 时 1001ms TLE。正确做法是一次前缀和：`pre[i]=` 前 i 个位置暗灯数，则第 i 盏亮灯的均衡度 $= pre_{i-1} - (pre_n - pre_i)$。
  2. **整数溢出**（提交2→3）：改成 O(n) 后仍 WA，原因是 `result` 用 `int`、输出 `%d`。均衡度是每盏亮灯贡献的累加，量级可到 O(n²)，`int` 放不下。改 `long long` + `%lld` 后 AC。
- **代价**：13:56 → 14:11，15 分钟收敛；2 次错提交贡献 40 分钟罚时。
- **怎么避免**：
  1. n ≥ 10⁵ 且看到「对每个位置统计左边/右边」的题，第一反应就是前缀和，不要写两层循环。
  2. 前缀和的正确式子先代数化简：`sum[i]-(sum[n-1]-sum[i]) = 2*sum[i]-sum[n-1]`，少一次减法少一处错。
  3. 累加量默认 `long long` + `%lld`。复杂度改对后还 WA，第一嫌疑就是溢出——这点在 No.25、No.30 已经栽过，本场是第三次。
