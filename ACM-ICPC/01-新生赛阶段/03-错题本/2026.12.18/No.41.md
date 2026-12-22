# No.41｜F. SubSerch and Sort

| 项 | 内容 |
| --- | --- |
| 题源 | 2024 暨南大学 ACM 程序设计新生赛（牛客 ID `97395`），<https://ac.nowcoder.com/acm/contest/97395/F> |
| 做题日期 | 2026-12-18（补做，非比赛当日；所有分钟记录向下取整） |
| 提交 | 2 次：约 2h13min Wrong Answer（57%）→ 约 2h43min 运行超时（71%），力竭放弃 |
| 结果 | **未 AC** |

> 口述记的是「约 2h40min WA / 3h TLE」，牛客真实提交时刻为 22:59:57 / 23:29:04（约 2h13min / 2h43min）。以牛客为准，差异如实记录。

## 题目

> 题面逐字摘录自 [`04-题面库/2024/2024-题面.md`](../../04-题面库/2024/2024-题面.md)。

## Problem F. SubSerch and Sort

**Time limit: 1 second · Memory limit: 512 MB**

平面给 $n$ 个点的初始点集 $S$。$q$ 次询问，每次给点 $a=(x_a,y_a)$，需在 $S$ 中找点 $p$ 使 $\sqrt{x_a^2+y_a^2}=\sqrt{x_p^2+y_p^2}$（即到原点距离相同）。

若有多个点符合，输出 **$x$ 最小**的点；$x$ 相同则输出 **$y$ 最小**的点。没找到输出 `Not Found`。

$n,q\le10^5$，$-10^9\le x_i,y_i\le10^9$。

## 提交记录

> 提交列表来自牛客比赛页「只看我的提交」；代码来自每个提交详情页 `<pre class="prettyprint">` 原文，**一字未改**。

### 提交1（运行ID 86027210，22:59:57，约 2h13min）答案错误，测试点通过率 57%

判题结果：答案错误（57%）。用 `pow(x,2)` 算距离平方，`qsort` 排序后**对每个询问线性扫描** $n$ 个点。

```c
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef struct position {
    int x;
    int y;
    long long d2;
} position;

int cmp(const void *pa,const void *pb) {
    position *r=(position*)pa;
    position *s=(position*)pb;
    if (r->d2!=s->d2) {
        return (r->d2>s->d2)-(r->d2<s->d2);
    } else if (r->x!=s->x) {
        return (r->x>s->x)-(r->x<s->x);
    } else {
        return (r->y>s->y)-(r->y<s->y);
    }
}

int main(void) {
    int n,q;
    int i;
    scanf("%d %d",&n,&q);
    
    position p[n];
    for (i=0;i<n;i++) {
        scanf("%d %d",&p[i].x,&p[i].y);
    }
    
    for (i=0;i<n;i++) {
        p[i].d2=(long long)pow(p[i].x,2)+(long long)pow(p[i].y,2);
    }
    qsort(p,n,sizeof(p[0]),cmp);
    
    int j;
//         for (j=0;j<n;j++) {
//         printf("%d %d\n",p[j].x,p[j].y);
//         }
    
    int x,y;
    for (i=0;i<q;i++) {
        scanf("%d %d",&x,&y);
        long long tempd2=(long long)pow(x,2)+(long long)pow(y,2);
        int ok=0;
        for (j=0;j<n;j++) {
            if (tempd2==p[j].d2) {
                printf("%d %d",p[j].x,p[j].y);
                ok=1;
                break;
            }
        }
        if (ok==0) {
                printf("Not Found");
        }
        if (i<q-1) {
            printf("\n");
        }
    }
    
    
    return 0;
}
```

### 提交2（运行ID 86027332，23:29:04，约 2h43min）运行超时，测试点通过率 71%

判题结果：运行超时（71%）。与提交1 差异：`pow(x,2)` 改成 `x*x`（建表和查询两处），注释掉调试 `printf`，删多余空行。你说的「只改了一个 pow 函数、不小心点到提交了」就是这次——**改动本身是对的**（见复盘），但暴露了算法复杂度问题。

```c
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef struct position {
    int x;
    int y;
    long long d2;
} position;

int cmp(const void *pa,const void *pb) {
    position *r=(position*)pa;
    position *s=(position*)pb;
    if (r->d2!=s->d2) {
        return (r->d2>s->d2)-(r->d2<s->d2);
    } else if (r->x!=s->x) {
        return (r->x>s->x)-(r->x<s->x);
    } else {
        return (r->y>s->y)-(r->y<s->y);
    }
}

int main(void) {
    int n,q;
    int i;
    scanf("%d %d",&n,&q);
    
    position p[n];
    for (i=0;i<n;i++) {
        scanf("%d %d",&p[i].x,&p[i].y);
    }
    
    for (i=0;i<n;i++) {
        p[i].d2=(long long)p[i].x*p[i].x+(long long)p[i].y*p[i].y;
//         printf("%lld\n",p[i].d2);
    }
    qsort(p,n,sizeof(p[0]),cmp);
    
    int j;
//         for (j=0;j<n;j++) {
//         printf("%d %d\n",p[j].x,p[j].y);
//         }
    
    int x,y;
    for (i=0;i<q;i++) {
        scanf("%d %d",&x,&y);
        long long tempd2=(long long)x*x+(long long)y*y;
        int ok=0;
        for (j=0;j<n;j++) {
            if (tempd2==p[j].d2) {
                printf("%d %d",p[j].x,p[j].y);
                ok=1;
                break;
            }
        }
        if (ok==0) {
            printf("Not Found");
        }
        if (i<q-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```

## 复盘

- **提交1 的 WA 真因**：`pow(x,2)` 返回 `double`。$x$ 可达 $10^9$，$x^2$ 达 $10^{18}$，远超 `double` 53 位尾数的精确整数上限（约 $9\times10^{15}$），强转 `long long` 后距离平方不准，相等判断失效。**这是「binom 精度」坑，和 No.39 C 题的 `double` 担心同源**。提交2 改成 `x*x` 正是正确修法。
- **提交2 的 TLE 真因**：`qsort` 排完序后，查询仍对每个询问 `for(j=0;j<n;j++)` 线性扫描——$O(nq)=10^{10}$，必超时。改 `pow` 只解决了正确性，没解决复杂度；通过率从 57% 升到 71% 后卡在 TLE。
- **排序 cmp 其实写对了**：按 `d2` 升序、`x` 升序、`y` 升序——正好满足题目「x 最小、y 最小」的优先级。**只要把线性扫描换成二分，就能用上这个排序**。
- **正确做法（O((n+q)log n)，本次未写出）**：
  1. 每个点算 `d2=(long long)x*x+(long long)y*y`（不用 `pow`）。
  2. 按 `(d2, x, y)` 升序 `qsort`。
  3. 每个询问算 `td2`，在 `p[0..n-1]` 里二分找第一个 `d2>=td2` 的位置（手写 lower_bound 比 `bsearch` 好控边界）。
  4. 该位置若存在且 `d2==td2`，输出 `p[pos].x, p[pos].y`（因已按 x、y 升序，第一个就是最小），否则 `Not Found`。
- **代价**：约 2h13min → 2h43min 卡 30 分钟，力竭放弃；2 次错提交未 AC 不计罚时。
- **怎么避免**：
  1. 算整数平方/乘积一律 `x*x`，**绝不用 `pow`**（`pow` 是浮点函数，精度坑）。
  2. 看到 $n,q\le10^5$ 就先否掉 $O(nq)$；排好序的数组要二分，不要线性扫。
  3. 通过率上升但仍不过，要分辨「答案错」还是「太慢」——TLE 是复杂度问题，别在精度上反复改。

### 正确做法代码（O((n+q)log n)，已过样例）

```c
#include <stdio.h>
#include <stdlib.h>
typedef struct { int x,y; long long d2; } Pos;
static Pos p[100005];
int cmp(const void *pa,const void *pb) {
  const Pos *a=pa, *b=pb;
  if (a->d2!=b->d2) return (a->d2>b->d2)-(a->d2<b->d2);
  if (a->x!=b->x) return (a->x>b->x)-(a->x<b->x);
  return (a->y>b->y)-(a->y<b->y);
}
int main(void) {
  int n,q; scanf("%d %d",&n,&q);
  for (int i=0;i<n;i++) {
    scanf("%d %d",&p[i].x,&p[i].y);
    p[i].d2=(long long)p[i].x*p[i].x+(long long)p[i].y*p[i].y;
  }
  qsort(p,n,sizeof(p[0]),cmp);
  for (int i=0;i<q;i++) {
    int x,y; scanf("%d %d",&x,&y);
    long long t=(long long)x*x+(long long)y*y;
    int l=0,r=n;                       // 找第一个 d2>=t, 左闭右开 [l,r)
    while (l<r) {
      int mid=l+(r-l)/2;
      if (p[mid].d2<t) l=mid+1; else r=mid;
    }
    // 因已按 (d2,x,y) 升序, 第一个 d2==t 的就是 x 最小、y 最小的点
    if (l<n && p[l].d2==t) printf("%d %d",p[l].x,p[l].y);
    else printf("Not Found");
    if (i<q-1) printf("\n");
  }
  return 0;
}
```

要点：二分是「第一个 $\ge t$」，找到后再判 `== t`；排序 cmp 和提交2 的一样，不用改——它已经保证了 `d2` 相同时 `x`、`y` 最小排在前面。
