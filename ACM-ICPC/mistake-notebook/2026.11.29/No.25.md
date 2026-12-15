# No.25｜F. 猪炒股

| 项 | 内容 |
| --- | --- |
| 题源 | 牛客竞赛「猪炒股」F 题，<https://ac.nowcoder.com/acm/contest/view-submission?submissionId=85765340>（运行ID 85765340） |
| 通过情况 | 练习页共 5 次提交：11-29 一天内 4 次未通过（14:36、14:55、15:46、15:47）+ 15:50:21 答案正确 |
| 做题日期 | 2026-11-29 |
| 结果 | 未通过 4 次（TLE 2 / WA 2），最终 Accepted |

## 题目

已知某只股票连续 n 天的价格，第 i 天单价为 p_i。交易中至多持有一股股票，不能借钱，也不能卖出未持有的股票；可按当天价格买入或卖出，无手续费，卖出后的现金可留到之后。

有 q 次独立询问，每次给定 L、R：你在第 L 天开始时**已持有一股股票**，可在第 L 天至第 R 天交易，并在第 R 天结束时卖出手中股票。求最多能获得多少现金。

输入：第一行 T（组数）；每组先 n q，再 n 个价格 p_i，接着 q 行 L R。输出：每个询问的最大现金，一行一个。

> 题面来源：牛客提交详情页（85765340）页面正文。该页无样例/数据范围展示，样例与限制见题面链接。

## 提交记录

### 提交1（运行ID 85760035，2026-11-29 14:55:51）运行超时（2011 ms，72.22 分）

判题结果：运行超时。每个询问都新建数组、逐段重算差分与正收益，复杂度 O(q·(R−L))。

```c
#include <stdio.h>

int main(void) {

    int T;
    int i,j;

    scanf("%d",&T);

    for (i=0;i<T;i++) {

        int n,q;
        scanf("%d %d",&n,&q);
        int p[n];

        for (j=0;j<n;j++) {
            scanf("%d",&p[j]);
        }

        int L,R;
        int k,t;
        for (j=0;j<q;j++) {

            scanf("%d %d",&L,&R);

            int temp[R-L+3];
            int diff[R-L+2];
            temp[0]=0;
            temp[R-L+2]=0;
            for (k=1,t=L-1;k<R-L+2;k++,t++) {
                temp[k]=p[t];
            }

            for (k=0;k<R-L+2;k++) {
                diff[k]=temp[k+1]-temp[k];
            }

            int money=0;
            for (k=0;k<R-L+2;k++) {
                if (diff[k]>0) {
                    money+=diff[k];
                }
            }

            printf("%d\n",money);
        }

    }

    return 0;
}
```

### 提交2（运行ID 85765340，2026-11-29 15:47:44）答案错误（88.89 分）

判题结果：答案错误。已改成 O(n+q) 前缀式做法，但 `maxprofit` 用 `int` 且输出用 `%d`。

```c
#include <stdio.h>

int main(void) {

    int T;
    int i,j;

    scanf("%d",&T);

    for (i=0;i<T;i++) {

        int n,q;
        scanf("%d %d",&n,&q);

        int p[n];
        int j,k;
        for (j=0;j<n;j++) {
            scanf("%d",&p[j]);
        }

        int maxprofit[n+1];
        maxprofit[0]=0;
        for (j=1;j<=n;j++) {
            maxprofit[j]=0;
        }
        for (j=1;j<n;j++) {
            if (p[j]>p[j-1]) {
                maxprofit[j+1]=maxprofit[j]+p[j]-p[j-1];
            } else {
                maxprofit[j+1]=maxprofit[j];
            }
        }

        for (j=0;j<q;j++) {
            int R,L;
            scanf("%d %d",&L,&R);
            printf("%d\n",p[L-1]+maxprofit[R]-maxprofit[L]);
        }
    }

    return 0;
}
```

### 提交0（运行ID 85758150，2026-11-29 14:36:44）运行超时（2001 ms，72.22 分）

判题结果：运行超时。这是最早的尝试：按"趋势"逐日模拟买卖（涨/平/跌分情况，case1~case7），每个询问 `for(k=L-1;k<=R-1;k++)` 逐天判断，O(q·区间)；且把 `printf` 放进了内层循环（每打印一次 money），逻辑也错。

```c
#include <stdio.h>

int main(void) {

    int T;
    int i,j;

    scanf("%d",&T);

    for (i=0;i<T;i++) {

        int n,q;
        scanf("%d %d",&n,&q);
        int p[n];

        for (j=0;j<n;j++) {
            scanf("%d",&p[j]);
        }

        int L,R;
        int k;
        for (j=0;j<q;j++) {

            scanf("%d %d",&L,&R);

            int money=0;
            int isnextdayexist;
            int ishave=1;
            int tendency=-1; //0代表下跌，1代表平，2代表上涨，-1代表不存在最后一天

            for (k=L-1;k<=R-1;k++) {

                //判断是否为最后一天
                if (k!=R-1) {
                    isnextdayexist=1;
                } else {
                    isnextdayexist=0;
                }

                tendency=-1; //抛出最后一天给case7
                //求趋势
                if (isnextdayexist==1) {
                    if (p[k]<p[k+1]) {
                        tendency=2; //上涨
                    } else if (p[k]==p[k+1]) {
                        tendency=1; //平
                    } else {
                        tendency=0; //下跌
                    }
                }

                //case1
                if (tendency==1) {
                    continue;
                }

                //case2,3
                if (tendency==0) {
                    if (ishave==0) {
                        continue;
                    } else {
                        money+=p[k];
                        ishave=0;
                        continue;
                    }
                }

                //case4,5,6
                if (tendency==2) {
                    if (ishave==1) {
                        continue;
                    } else {
                        if (money>=p[k]) {
                            money-=p[k];
                            ishave=1;
                            continue;
                        } else {
                            continue;
                        }
                    }
                }

                //case7
                if (isnextdayexist==0&&ishave==1) {
                    ishave=0;
                    money+=p[k];
                }

                //output
                printf("%d\n",money);

            }
        }

    }

    return 0;
}
```

### 提交2.5（运行ID 85765246，2026-11-29 15:46:51）答案错误（88.89 分）

判题结果：答案错误。已改成预处理"上升段收益"前缀 `maxprofit[]`，但漏初始化 `maxprofit[1]`（用 `for(j=1;j<n;j++)` 从 j=1 开始赋值 j+1，实际覆盖了 [2..n]，`maxprofit[1]` 保持为 0），并且仍用 `int` + `%d`。

```c
#include <stdio.h>

int main(void) {

    int T;
    int i,j;

    scanf("%d",&T);

    for (i=0;i<T;i++) {

        int n,q;
        scanf("%d %d",&n,&q);

        int p[n];
        int j,k;
        for (j=0;j<n;j++) {
            scanf("%d",&p[j]);
        }

        int maxprofit[n+1];
        maxprofit[0]=0;
        for (j=1;j<n;j++) {
            maxprofit[j]=0;
        }
        for (j=1;j<n;j++) {
            if (p[j]>p[j-1]) {
                maxprofit[j+1]=maxprofit[j]+p[j]-p[j-1];
            } else {
                maxprofit[j+1]=maxprofit[j];
            }
        }

        for (j=0;j<q;j++) {
            int R,L;
            scanf("%d %d",&L,&R);
            printf("%d\n",p[L-1]+maxprofit[R]-maxprofit[L]);
        }
    }

    return 0;
}
```

### 提交3（运行ID 85765600，2026-11-29 15:50:21）Accepted

判题结果：答案正确。与提交2 只差类型：`long long maxprofit[]` + `%lld` 输出。

```c
#include <stdio.h>

int main(void) {

    int T;
    int i,j;

    scanf("%d",&T);

    for (i=0;i<T;i++) {

        int n,q;
        scanf("%d %d",&n,&q);

        int p[n];
        int j,k;
        for (j=0;j<n;j++) {
            scanf("%d",&p[j]);
        }

        long long maxprofit[n+1];
        maxprofit[0]=0;
        maxprofit[1]=0;
        for (j=1;j<n;j++) {
            if (p[j]>p[j-1]) {
                maxprofit[j+1]=maxprofit[j]+p[j]-p[j-1];
            } else {
                maxprofit[j+1]=maxprofit[j];
            }
        }

        for (j=0;j<q;j++) {
            int R,L;
            scanf("%d %d",&L,&R);
            printf("%lld\n",p[L-1]+maxprofit[R]-maxprofit[L]);
        }
    }

    return 0;
}
```

> **数据更正（2026-12-14）**：早期记录里"10-17/10-18 的 85082637 / 85085233 / 85090060 三次猪炒股 WA"经逐条核验为**错误数据**——练习页（用户 626346193 的全部 27 次提交，3 页已翻完）中**不存在**这些猪炒股提交；`85082637` 实际是他人（周金倩-26大数据）的「买文具」AC 提交。牛客练习页"运行ID"与详情页 submissionId 不完全对应，这几个 ID 被误记。猪炒股真实提交只有上述 5 次（11-29），4 份未通过代码现已全部收录，无待补项。

## 复盘

- **错在哪（三类错误）**：
  1. **逐日模拟 + 输出位置错**（提交0 / 85758150，TLE 2001ms）：按"涨/平/跌"逐天模拟买卖，每个询问 `for(k=L-1;k<=R-1;k++)` 逐天判断，O(q·区间)；而且 `printf` 写在内层循环里，每处理一天就输出一次，逻辑完全错。
  2. **算法复杂度**（提交1 / 85760035，TLE 2011ms）：改成每个询问新建 `temp`/`diff` 数组、重新遍历 [L,R] 累加正差值，仍是 O(q·区间长度)。正确做法是**一次预处理**全数组的"上升段收益"前缀 `maxprofit[j]`，之后每个询问 O(1) 回答：`p[L-1] + maxprofit[R] - maxprofit[L]`。
  3. **整数溢出 + 前缀漏初始化**（提交2 / 85765340，WA 88.89）：思路已对，但 `maxprofit` 声明为 `int`、`printf` 用 `%d`，价格差累加可能超 2^31 溢出。另外前缀初始化用 `for(j=1;j<n;j++) maxprofit[j]=0`，第二个循环又从 j=1 写 `maxprofit[j+1]`，导致 `maxprofit[1]` 未被显式赋值（提交3 AC 版补了 `maxprofit[1]=0`）。改 `long long` + `%lld` 并补齐初始化后 AC。
- **代价**：11-29 当天连续 4 次未通过（14:36 TLE → 14:55 TLE → 15:46 WA → 15:47 WA），15:50 收敛。
- **怎么避免**：
  1. 看到"q 次独立区间询问"先想**预处理 + O(1) 查询**，不要每个询问重扫区间。
  2. 凡是"价格 × 天数""累加差值"这类可能很大的量，**默认用 `long long`，输出用 `%lld`**——这是本错题本里第二次栽在整数范围上（第一次是洛谷/其他）。写完先看数据范围再定类型。
  3. 88.89 分这种"只差一点"的 WA，优先怀疑类型/边界，别急着改算法。
