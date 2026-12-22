# No.46｜D. 苏神的荣耀！

| 项 | 内容 |
| --- | --- |
| 题源 | 2023 暨南大学 ACM 程序设计新生赛（牛客 ID `68889`），<https://ac.nowcoder.com/acm/contest/68889/D> |
| 做题日期 | 2026-12-19 补做（第 2 天；分钟从 12min 基准起算） |
| 提交 | 1 次：约 +67min 答案错误（力竭放弃，未 AC） |
| 结果 | **未 AC** |

## 题目

> 题面逐字摘录自 [`04-题面库/2023/2023-题面.md`](../../04-题面库/2023/2023-题面.md)。

## Problem D. 苏神的荣耀！

$N$ 个成员，每人接棒 $t_0$、冲刺 $t_1$、传棒 $t_2$。安排顺序使 $N\times100$ 接力最快。**第一棒不用接棒（省 $t_0$），最后一棒不用传棒（省 $t_2$）**。输出首棒名、末棒名与最短总时间。$2\le N\le10^5$，$0<t_0,t_1,t_2\le10^8$。保证答案唯一（不会两人接棒、传棒时间均相同）。

样例：`Moxin 12 12 12 / Mayor 34 56 78 / Chongtian 9 66 4 / Redbro 4 5 33 / Xiaoming 8 55 2` → `Moxin Mayor` / `300`。

## 提交记录

> 提交列表来自牛客比赛页「只看我的提交」；代码来自提交详情页 `<pre class="prettyprint">` 原文，**一字未改**。

### 提交1（运行ID 86028248，10:00:16，约 +67min）答案错误

判题结果：答案错误。两处 bug：①`printf("%d",sumt)` 用 `%d` 打 `long long`，N=1e5、t≤1e8 时总和达 $10^{13}$ 级，截断必错；②贪心「增量比较」逻辑在首末棒为同一人时失效，输出同一个名字两次（构造 `A 100 1 100 / B 99 1 1 / C 1 1 99` 会输出 `A A`、`203`，正确应省 $t_0(A)+t_2(C)=199$）。

```c
#include <stdio.h>

typedef struct member {
    int t0;
    int t1;
    int t2;
    char s[25];
} member;

int main(void) {
    int N;
    int i;
    scanf("%d",&N);
    
    member m[N];
    long long sumt=0;
    
    int t0max;
    int t0maxmem;
    int t2max;
    int t2maxmem;
    
    for (i=0;i<N;i++) {
        scanf("%s %d %d %d",m[i].s,&m[i].t0,&m[i].t1,&m[i].t2);
        sumt+=(m[i].t0+m[i].t1+m[i].t2);
        if (i==0) {
            t0max=m[i].t0;
            t0maxmem=i;
            t2max=m[i].t2;
            t2maxmem=i;
        } else {
            if (m[i].t0>t0max||m[i].t2>t2max) {
                if (m[i].t0-t0max>m[i].t2-t2max) {
                    t0max=m[i].t0;
                    t0maxmem=i;
                } else {
                    t2max=m[i].t2;
                    t2maxmem=i;
                }
            }
        }
        
    }
    sumt-=(long long)(t0max+t2max);
    
    printf("%s %s\n",m[t0maxmem].s,m[t2maxmem].s);
    printf("%d",sumt);
    
    return 0;
}
```

## 复盘

- **正确模型**：总时间 $=\sum(t_0+t_1+t_2)-t_0(\text{首棒})-t_2(\text{末棒})$，首末必须**不同人**。所以是「最大化两个不同人的 $t_0$ 与 $t_2$ 之和」。
- **正确做法**：先找 $t_0$ 最大者 A、$t_2$ 最大者 B。
  - 若 $A\ne B$：首棒 A、末棒 B，省 $t_0(A)+t_2(B)$。
  - 若 $A==B$：只有两种合法组合——「A 首棒 + $t_2$ 次大者末棒」省 $t_0(A)+t_2'$，或「$t_0$ 次大者首棒 + A 末棒」省 $t_0'+t_2(A)$，取更大者。一次线性扫描即可同时维护 $t_0/t_2$ 的最大与次大。
  - 样例正是 $A==B$（Mayor 的 $t_0=34$、$t_2=78$ 都最大）：$t_2$ 次大是 Redbro 33（省 34+33=67），$t_0$ 次大是 Moxin 12（省 12+78=90），取后者 → 首 Moxin、末 Mayor、$390-90=300$。
- **原代码的增量比较为什么错**：它把「$t_0$ 最大」和「$t_2$ 最大」当两个独立变量贪心更新，一旦同一人同时是两者最大，就会输出同名两次；且「谁增量大就更新谁」没有考虑次大值，逻辑不成立。
- **类型坑**：`sumt` 是 `long long`，输出必须 `%lld`。编译已报 `-Wformat` 警告——现场用 `gcc -Wall` 过一遍就能抓到。
- **怎么避免**：见到「首/尾各省一个量、且不能同一人」，先写公式，再分「最大者不同 / 相同」两种情况，别直接上贪心增量。
