# No.37｜D. 面个试要求怎么这么多

| 项 | 内容 |
| --- | --- |
| 题源 | 2025 暨南大学 ACM 大学生程序设计新生赛（牛客 ID `124802`），<https://ac.nowcoder.com/acm/contest/124802/D> |
| 通过情况 | **比赛 5 小时内未 AC**（你的记录：8% / 28% / 71% / 无变化，4 次 WA）；牛客共 7 次提交，18:57 那次 Accepted 是比赛结束后的补做 |
| 做题日期 | 2026-12-17（补做） |
| 结果 | **比赛内未 AC**；赛后补做经历 WA/超时后于 18:57 答案正确——不计入比赛成绩与罚时 |

## 题目

> 题面逐字摘录自 [`04-题面库/2025/2025-题面.md`](../../04-题面库/2025/2025-题面.md)（官方 PDF 逐字提取，LaTeX 保留原样）。

Input file: standard input
Output file: standard output
Time limit: $1 second$
Memory limit: $256 megabytes$
Fan 所在的公司今年又来了 n($3 \leq n \leq 2 \times 10^5$) 个面试者。在他们来之前, 系统已经安
排好了他们的面试顺序, 因此 Fan 并不能改变他们来公司的顺序。但是 Fan 作为面试工
作者, 他可以安排他们来公司的时间段。系统根据面试人的履历, 给出了每个人的社交属
性, 我们用 $a_i$ 表示第 i 个人的社交属性。Fan 所在的项目非常重视团队配合, 因此他希
望来面试的人两两一组进行考核。面试场地分为等待区和面试区。对于第 i 个到达公司
的人, 其严格遵循以下选队友的原则:
• 若等待区有人的社交属性跟其一样, 那么他就会跟那个人组队, 然后进入面试区面
试。
• 否则, 其会待在等待区, 直至有与其相同社交属性的人来到公司。
现在 Fan 可以安排若干人上午进行面试, 若干人下午进行面试, 若干人晚上进行面试。为
了维护公司形象, Fan 不希望在上午, 下午, 晚上任意一场面试结束后依然有人在等待区
等待, 同时每个时间段都必须有至少一人前来面试。他希望你给出安排面试的方案数。
两种面试方案不同当且仅当存在一个人, 其面试的时间段不同。
Input
每个测试点有多组测试数据。
对于每个测试点, 第一行输入一个整数 T ($1 \leq T \leq 5 \times 10^4$), 表示数据组数。
对于每组数据, 第一行一个整数 n($3 \leq n \leq 2 \times 10^5$), 表示数组大小。第二行 n 个整数,
$a_1$, $a_2$, ..., $a_n$($0 \leq a_i \leq n$), 第 i 个来面试的人的社交属性。
数据保证对于每个测试点, n 的和不超过 $2 \times 10^5$。
Output
对于每组测试数据, 输出一行整数, 表示面试的方案数。
Example
**样例**（官方 PDF 双栏表格精确还原）

输入：
```
3
6
1 1 1 1 1 1
8
1 2 2 1 3 3 3 3
6
1 2 2 2 3 2
```

输出：
```
1
1
0
```

Note
对于第一组数据, 唯一的方案是安排第 $1$, $2$ 号上午进行面试; $3$, $4$ 号下午进行面
试; $5$, $6$ 号晚上进行面试。
对于第二组数据, 唯一的方案是安排第 $1$, $2$, $3$, $4$ 号上午进行面试; $5$, $6$ 号下午进
行面试; $7$, $8$ 号晚上进行面试。
## 提交记录

> 提交数据来自牛客比赛页「只看我的提交」（用户 牛客626346193号），代码来自各提交详情页 `<pre class="prettyprint">` 原文，一字未改。
> 注意：你记得对——**比赛 5 小时结束时 D 未 AC**。牛客 18:57:32 那次「答案正确」发生在比赛结束**之后**，是赛后补做，不计入比赛成绩与罚时。下面 7 次提交按牛客原文收录（时间戳为补做当天的绝对时间，与你的相对分钟记录不是同一套计时，不强行对应）。

### 提交1（运行ID 86014964，2026-12-17 17:08:39）答案错误

判题结果：答案错误。假设社交属性只有 3 种（`int cnt[3]`，`for(i=0;i<3;i++)`），即当时以为「取 1 到 3」；通过率 8%。题面实际是 $0 \leq a_i \leq n$。

```c
#include <stdio.h>

int main(void) {
    int T;
    int t;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        // input
        int n;
        scanf("%d",&n);
        
        int a[n];
        
        int i;
        for (i=0;i<n;i++) {
            scanf("%d",&a[i]);
        }
        
        if (n%2!=0) {
            // ������������ض�û�з���
            printf("0");
        } else {
            // �����ż��
            int cnt[3]={0};
            for (i=0;i<n;i++) {
                cnt[a[i]-1]++;
            }
            if (cnt[0]%2!=0||cnt[1]%2!=0||cnt[2]%2!=0) {
                // �ų�û�з��������
                printf("0");
            } else {
                // ���㷽����
                int j;
                int jcnt=0;
                for (j=1;j<=n-3;j+=2) {
                    for (i=0;i<3;i++) {
                        cnt[i]=0;
                    }
                    for (i=0;i<=j;i++) {
                        cnt[a[i]-1]++;
                    }
                    if (cnt[0]%2==0&&cnt[1]%2==0&&cnt[2]%2==0) {
                        jcnt++;
                    }
                }
                long long result=(long long)jcnt*(jcnt-1)/2;
                printf("%lld",result);
            }
        }
        if (t<T-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```
### 提交2（运行ID 86015309，2026-12-17 18:11:35）运行超时

判题结果：运行超时。把 cnt 改成 `cnt[n]` 并遍历 n 种属性，同时加 `n%2!=0||n==4` 特判；但内层仍 O(n²)，1001ms TLE。

```c
#include <stdio.h>

int main(void) {
    int T;
    int t;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        // input
        int n;
        scanf("%d",&n);
        
        int a[n];
        
        int i;
        for (i=0;i<n;i++) {
            scanf("%d",&a[i]);
        }
        
        if (n%2!=0||n==4) {
            // �����������4���ض�û�з���
            printf("0");
        } else {
            // �����ż��
            int cnt[n];
            for (i=0;i<n;i++) {
                cnt[i]=0;
            }
            for (i=0;i<n;i++) {
                cnt[a[i]-1]++;
            }
            int flag1=0;
            for (i=0;i<n;i++) {
                if (cnt[i]%2!=0) {
                    flag1=1;
                    break;
                }
            }
            if (flag1==1) {
                // �ų�û�з��������
                printf("0");
            } else {
                // ���㷽����
                int j;
                int jcnt=0;
                for (j=1;j<=n-3;j+=2) {
                    for (i=0;i<n;i++) {
                        cnt[i]=0;
                    }
                    for (i=0;i<=j;i++) {
                        cnt[a[i]-1]++;
                    }
                    int flag2=1;
                    for (i=0;i<n;i++) {
                        if (cnt[i]%2!=0) {
                            flag2=0;
                            break;
                        }
                    }
                    if (flag2==1) {
                        jcnt++;
                    }
                }
                long long result=(long long)jcnt*(jcnt-1)/2;
                printf("%lld",result);
            }
        }
        if (t<T-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```
### 提交3（运行ID 86015385，2026-12-17 18:30:29）答案错误

判题结果：答案错误。改用「奇偶反转」：`iseven[a[i]-1]` 代替计数奇偶（AI 提示的做法）。但仍假设属性从 1 开始，用 `a[i]-1` 做下标；通过率 28%。

```c
#include <stdio.h>

int main(void) {
    int T;
    int t;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        // input
        int n;
        scanf("%d",&n);
        
        int a[n];
        
        int i;
        for (i=0;i<n;i++) {
            scanf("%d",&a[i]);
        }
        
        if (n%2!=0||n==4) {
            // �����������4���ض�û�з���
            printf("0");
        } else {
            // �����ż��
            int iseven[n];
            for (i=0;i<n;i++) {
                iseven[i]=1;
            }
            for (i=0;i<n;i++) {
                if (iseven[a[i]-1]==1) {
                    iseven[a[i]-1]=0;
                } else {
                    iseven[a[i]-1]=1;
                }
            }
            int flag1=0;
            for (i=0;i<n;i++) {
                if (iseven[a[i]-1]==0) {
                    flag1=1;
                    break;
                }
            }
            if (flag1==1) {
                // �ų�û�з��������
                printf("0");
            } else {
                // ���㷽����
                int j;
                int jcnt=0;
                int partoddnum=0;
                for (i=0;i<n;i++) {
                    iseven[i]=1;
                }
                for (j=1;j<=n-3;j+=2) {
                    if (iseven[a[j]-1]==1) {
                        iseven[a[j]-1]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j]-1]=1;
                        partoddnum--;
                    }
                    if (iseven[a[j-1]-1]==1) {
                        iseven[a[j-1]-1]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j-1]-1]=1;
                        partoddnum--;
                    }
                    if (partoddnum==0) {
                        jcnt++;
                    }
                }
                long long result=(long long)jcnt*(jcnt-1)/2;
                printf("%lld",result);
            }
        }
        if (t<T-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```
### 提交4（运行ID 86015437，2026-12-17 18:45:16）答案错误

判题结果：答案错误。在提交3 基础上改动很小（仅一处空行），等价于重复提交同一思路；通过率 28%。

```c
#include <stdio.h>

int main(void) {
    int T;
    int t;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        // input
        int n;
        scanf("%d",&n);
        
        int a[n];
        
        int i;
        for (i=0;i<n;i++) {
            scanf("%d",&a[i]);
        }
        
        if (n%2!=0||n==4) {
            // �����������4���ض�û�з���
            printf("0");
        } else {
            // �����ż��
            int iseven[n];
            for (i=0;i<n;i++) {
                iseven[i]=1;
            }
            for (i=0;i<n;i++) {
                if (iseven[a[i]-1]==1) {
                    iseven[a[i]-1]=0;
                } else {
                    iseven[a[i]-1]=1;
                }
            }
            int flag1=0;
            for (i=0;i<n;i++) {
                if (iseven[a[i]-1]==0) {
                    flag1=1;
                    break;
                }
            }
            if (flag1==1) {
                // �ų�û�з��������
                printf("0");
            } else {
                // ���㷽����
                int j;
                int jcnt=0;
                int partoddnum=0;
                for (i=0;i<n;i++) {
                    iseven[i]=1;
                }
                for (j=1;j<=n-3;j+=2) {
                    if (iseven[a[j]-1]==1) {
                        iseven[a[j]-1]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j]-1]=1;
                        partoddnum--;
                    }
                    if (iseven[a[j-1]-1]==1) {
                        iseven[a[j-1]-1]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j-1]-1]=1;
                        partoddnum--;
                    }
                    
                    if (partoddnum==0) {
                        jcnt++;
                    }
                }
                long long result=(long long)jcnt*(jcnt-1)/2;
                printf("%lld",result);
            }
        }
        if (t<T-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```
### 提交5（运行ID 86015467，2026-12-17 18:52:59）答案错误

判题结果：答案错误。**关键修正**：所有 `a[i]-1` 改为 `a[i]`，数组 `a[n]` 改 `a[n+1]`——发现 ai 取值是 0 到 n（不是 1 到 n），下标不需要减 1。通过率升到 71%。

```c
#include <stdio.h>

int main(void) {
    int T;
    int t;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        // input
        int n;
        scanf("%d",&n);
        
        int a[n+1];
        
        int i;
        for (i=0;i<n;i++) {
            scanf("%d",&a[i]);
        }
        
        if (n%2!=0||n==4) {
            // �����������4���ض�û�з���
            printf("0");
        } else {
            // �����ż��
            int iseven[n];
            for (i=0;i<n;i++) {
                iseven[i]=1;
            }
            for (i=0;i<n;i++) {
                if (iseven[a[i]]==1) {
                    iseven[a[i]]=0;
                } else {
                    iseven[a[i]]=1;
                }
            }
            int flag1=0;
            for (i=0;i<n;i++) {
                if (iseven[a[i]]==0) {
                    flag1=1;
                    break;
                }
            }
            if (flag1==1) {
                // �ų�û�з��������
                printf("0");
            } else {
                // ���㷽����
                int j;
                int jcnt=0;
                int partoddnum=0;
                for (i=0;i<n;i++) {
                    iseven[i]=1;
                }
                for (j=1;j<=n-3;j+=2) {
                    if (iseven[a[j]]==1) {
                        iseven[a[j]]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j]]=1;
                        partoddnum--;
                    }
                    if (iseven[a[j-1]]==1) {
                        iseven[a[j-1]]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j-1]]=1;
                        partoddnum--;
                    }
                    
                    if (partoddnum==0) {
                        jcnt++;
                    }
                }
                long long result=(long long)jcnt*(jcnt-1)/2;
                printf("%lld",result);
            }
        }
        if (t<T-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```
### 提交6（运行ID 86015475，2026-12-17 18:55:53）答案错误

判题结果：答案错误。只改一处：`iseven[n]` → `iseven[n+1]`（把 iseven 数组也开到 n+1）。通过了大部分点，但两个重置 iseven 的循环仍是 `i<n`，没覆盖到新加的下标 n。

```c
#include <stdio.h>

int main(void) {
    int T;
    int t;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        // input
        int n;
        scanf("%d",&n);
        
        int a[n+1];
        
        int i;
        for (i=0;i<n;i++) {
            scanf("%d",&a[i]);
        }
        
        if (n%2!=0||n==4) {
            // �����������4���ض�û�з���
            printf("0");
        } else {
            // �����ż��
            int iseven[n+1];
            for (i=0;i<n;i++) {
                iseven[i]=1;
            }
            for (i=0;i<n;i++) {
                if (iseven[a[i]]==1) {
                    iseven[a[i]]=0;
                } else {
                    iseven[a[i]]=1;
                }
            }
            int flag1=0;
            for (i=0;i<n;i++) {
                if (iseven[a[i]]==0) {
                    flag1=1;
                    break;
                }
            }
            if (flag1==1) {
                // �ų�û�з��������
                printf("0");
            } else {
                // ���㷽����
                int j;
                int jcnt=0;
                int partoddnum=0;
                for (i=0;i<n;i++) {
                    iseven[i]=1;
                }
                for (j=1;j<=n-3;j+=2) {
                    if (iseven[a[j]]==1) {
                        iseven[a[j]]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j]]=1;
                        partoddnum--;
                    }
                    if (iseven[a[j-1]]==1) {
                        iseven[a[j-1]]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j-1]]=1;
                        partoddnum--;
                    }
                    
                    if (partoddnum==0) {
                        jcnt++;
                    }
                }
                long long result=(long long)jcnt*(jcnt-1)/2;
                printf("%lld",result);
            }
        }
        if (t<T-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```
### 提交7（运行ID 86015485，2026-12-17 18:57:32）答案正确（赛后补做，不计入比赛）

判题结果：答案正确（比赛结束后）。把两处 `for(i=0;i<n;i++) iseven[i]=1` 改成 `for(i=0;i<=n;i++)`——即你赛后说的「没改重置 iseven 的两个循环次数」。改完才 AC；比赛内没来得及走到这一步。

```c
#include <stdio.h>

int main(void) {
    int T;
    int t;
    scanf("%d",&T);
    
    for (t=0;t<T;t++) {
        // input
        int n;
        scanf("%d",&n);
        
        int a[n+1];
        
        int i;
        for (i=0;i<n;i++) {
            scanf("%d",&a[i]);
        }
        
        if (n%2!=0||n==4) {
            // �����������4���ض�û�з���
            printf("0");
        } else {
            // �����ż��
            int iseven[n+1];
            for (i=0;i<=n;i++) {
                iseven[i]=1;
            }
            for (i=0;i<n;i++) {
                if (iseven[a[i]]==1) {
                    iseven[a[i]]=0;
                } else {
                    iseven[a[i]]=1;
                }
            }
            int flag1=0;
            for (i=0;i<n;i++) {
                if (iseven[a[i]]==0) {
                    flag1=1;
                    break;
                }
            }
            if (flag1==1) {
                // �ų�û�з��������
                printf("0");
            } else {
                // ���㷽����
                int j;
                int jcnt=0;
                int partoddnum=0;
                for (i=0;i<=n;i++) {
                    iseven[i]=1;
                }
                for (j=1;j<=n-3;j+=2) {
                    if (iseven[a[j]]==1) {
                        iseven[a[j]]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j]]=1;
                        partoddnum--;
                    }
                    if (iseven[a[j-1]]==1) {
                        iseven[a[j-1]]=0;
                        partoddnum++;
                    } else {
                        iseven[a[j-1]]=1;
                        partoddnum--;
                    }
                    
                    if (partoddnum==0) {
                        jcnt++;
                    }
                }
                long long result=(long long)jcnt*(jcnt-1)/2;
                printf("%lld",result);
            }
        }
        if (t<T-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```
## 复盘

- **卡在哪（四层问题叠加，比赛内没能解出，赛后才 AC）**：
  1. **读题错两次**：先以为属性取 1~3（`cnt[3]`，提交1），后以为 1~n（用 `a[i]-1` 做下标，提交3/4），最后才发现题面写的是 $0 \leq a_i \leq n$（提交5 改成 `a[i]`）。题面 Input 段原文：`$a_1, a_2, ..., a_n(0 \leq a_i \leq n)$`——一开始抄准就能省掉至少 4 次提交。
  2. **复杂度**：O(n²) 遍历导致 TLE（提交2），需要按属性值用奇偶状态 O(n) 处理。
  3. **数组长度与重置循环不同步**：提交5 把 `a[n]`→`a[n+1]`，提交6 才把 `iseven[n]`→`iseven[n+1]`，提交7 才发现两个重置循环还是 `i<n` 要改成 `i<=n`。这就是你说的「改了 an 长度没改 iseven 长度、也没改重置循环次数」——三处分散在同一份代码里，必须一起改。
  4. **无效提交**：提交4（18:45）与提交3 代码几乎相同（只多一个空行），等于没改就重交，白白浪费一次提交。
- **代价**：比赛内 4 次 WA 未 AC，直接丢掉这题的分数；赛后又反复调试到 18:57 才 AC，但已不影响比赛排名（21 名，未达三等奖）。
- **正确思路**：
  1. **先把范围抄到纸上**：本题 $a_i \in [0, n]$，含 0。所有以 `a[i]` 为下标的地方直接用 `a[i]`，不要 `-1`。
  2. 按属性值分组，用「出现次数的奇偶性」（`iseven[value]` 翻转）判断能否三段划分，避免 O(n²)。
  3. **改数组长度时全文件搜一遍**：声明、`for` 初始化/重置、遍历上界——`an`/`iseven`/两个重置循环，四处必须同时到 `n+1` / `<=n`。
  4. 提交前 diff 上一次：代码没实质变化就别交（提交4 的教训）。
