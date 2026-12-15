# No.22｜P1789 【Mc生存】插火把

| 项 | 内容 |
| --- | --- |
| 题源 | 洛谷 P1789 【Mc生存】插火把，<https://www.luogu.com.cn/problem/P1789> |
| 通过情况 | 该题当天 3 次提交（2 次 Unaccepted + 1 次 Accepted） |
| 做题日期 | 2026-12-10 |
| 结果 | 14:50 与 14:56 两次 Unaccepted（均 60 分），14:58 答案正确 |

## 题目

> 洛谷 P1789 【Mc生存】插火把｜时间 1.00s｜内存 125.00MB｜难度：普及−｜<https://www.luogu.com.cn/problem/P1789>

### 题目描述

话说有一天，linyorson 在"我的世界"中开了一个 n×n 的方阵。现在他有 m 个火把和 k 个萤石，分别放在 (x_i, y_i) 的位置。已知没有光并且没放东西的地方会生成怪物，请问在这个方阵中有几个点会生成怪物？

**注意，本题中火把与萤石的照明范围与原版 Minecraft 不尽相同，请以本题描述为准。**

- **火把**：照亮以自身为中心的 5×5 方形内、**曼哈顿距离 ≤ 2** 的格子（即十字菱形范围）。
- **萤石**：照亮以自身为中心的整个 5×5 方形（含边界），不受曼哈顿距离限制。

### 输入格式

输入共 m+k+1 行。

第一行为两个正整数 n、m 和一个非负整数 k。

第 2 到 m+1 行，每行两个正整数 x_i, y_i，表示各个火把的位置。

第 m+2 到 m+k+1 行，每行两个正整数 x_i, y_i，表示各个萤石的位置。

数据中可能没有萤石，但一定有火把。

### 输出格式

有几个点会生出怪物。

### 输入输出样例

输入 #1
```
5 1 0
3 3
```
输出 #1
```
12
```

### 说明/提示

数据保证 n、m、k 在题面范围内。越界格子（行列 <1 或 >n）直接跳过，不要回绕。

## 提交记录

### 提交1（R314638392，2026-12-10 14:50:05）

判题结果：Unaccepted，60 分。5 个测试点中 #2、#3 TLE，其余 AC。

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n,m,k;
    scanf("%d %d %d",&n,&m,&k);

    int i,j;
    int a[n][n];

    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            a[i][j]=0;
        }
    }

    int x,y;
    int r,s;
    for (i=0;i<m;i++) {
        scanf("%d %d",&x,&y);
        x--;
        y--;
        for (r=x-2;r<=x+2;r++) {
            for (s=y-2;s<=y+2;s++) {
                if (r<0) {
                    r=0;
                } else if (r>n-1) {
                    r=n-1;
                }
                if (s<0) {
                    s=0;
                } else if (s>n-1) {
                    s=n-1;
                }
                if (abs(r-x)+abs(s-y)<=2) {
                    a[r][s]=1;
                }
            }
        }
    }

    for (i=0;i<k;i++) {
        scanf("%d %d",&x,&y);
        x--;
        y--;
        for (r=x-2;r<=x+2;r++) {
            for (s=y-2;s<=y+2;s++) {
                if (r<0) {
                    r=0;
                } else if (r>n-1) {
                    r=n-1;
                }
                if (s<0) {
                    s=0;
                } else if (s>n-1) {
                    s=n-1;
                }
                a[r][s]=1;
            }
        }
    }

    int cnt=0;
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            if (a[i][j]==0) {
                cnt++;
            }
        }
    }

    printf("%d",cnt);

    return 0;
}
```

### 提交2（R314639124，2026-12-10 14:56:02）

判题结果：Unaccepted，60 分。5 个测试点中 #2、#3 TLE，其余 AC。

```c
#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int n,m,k;
    scanf("%d %d %d",&n,&m,&k);
    int i,j;
    int a[n][n];
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            a[i][j]=0;
        }
    }
    int x,y;
    int r,s;
    for (i=0;i<m;i++) {
        scanf("%d %d",&x,&y);
        x--;
        y--;
        for (r=x-2;r<=x+2;r++) {
            for (s=y-2;s<=y+2;s++) {
                if (r<0) {
                    r=0;
                } else if (r>n-1) {
                    r=n-1;
                }
                if (s<0) {
                    s=0;
                } else if (s>n-1) {
                    s=n-1;
                }
                if (abs(r-x)+abs(s-y)<=2) {
                    a[r][s]=1;
                }
            }
        }
    }

    for (i=0;i<k;i++) {
        scanf("%d %d",&x,&y);
        x--;
        y--;
        for (r=x-2;r<=x+2;r++) {
            for (s=y-2;s<=y+2;s++) {
                if (r<0) {
                    r=0;
                } else if (s<0) {
                    s=0;
                } else if (s>n-1) {
                    s=n-1;
                }
                a[r][s]=1;
            }
        }
    }

    int cnt=0;
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            if (a[i][j]==0) {
                cnt++;
            }
        }
    }

    printf("%d",cnt);

    return 0;
}
```

### 提交3（R314639484，2026-12-10 14:58:42）

判题结果：Accepted，100 分，5 个测试点全过。

```c
#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int n,m,k;
    scanf("%d %d %d",&n,&m,&k);
    int i,j;
    int a[n][n];
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            a[i][j]=0;
        }
    }
    int x,y;
    int r,s;
    for (i=0;i<m;i++) {
        scanf("%d %d",&x,&y);
        x--;
        y--;
        for (r=x-2;r<=x+2;r++) {
            for (s=y-2;s<=y+2;s++) {
                if (r<0||r>n-1||s<0||s>n-1) {
                    continue;
                }
                if (abs(r-x)+abs(s-y)<=2) {
                    a[r][s]=1;
                }
            }
        }
    }

    for (i=0;i<k;i++) {
        scanf("%d %d",&x,&y);
        x--;
        y--;
        for (r=x-2;r<=x+2;r++) {
            for (s=y-2;s<=y+2;s++) {
                if (r<0||r>n-1||s<0||s>n-1) {
                    continue;
                }
                a[r][s]=1;
            }
        }
    }

    int cnt=0;
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            if (a[i][j]==0) {
                cnt++;
            }
        }
    }

    printf("%d",cnt);

    return 0;
}
```

## 复盘

- **错在哪**：两次都错在越界处理——在 `for (r=x-2;r<=x+2;r++)` 的**循环体里直接改循环变量** `r`/`s`，导致边界外的坐标被强行拉回 0 或 n-1 后又被 `r++` 推走，`r>n-1` 反复把 r 按回 n-1 → 死循环，#2、#3 TLE。两版代码有区别：
  - **提交1（14:50）**：火把段与怪物段的 clamp 都写全了（`r<0`/`r>n-1`、`s<0`/`s>n-1` 四个分支齐全），纯粹是"循环体内改循环变量"导致反复回拉、TLE。
  - **提交2（14:56）**：与提交1 同构，但怪物段的 clamp **漏了 `r>n-1` 分支**（只有 `if(r<0) r=0; else if(s<0) s=0; else if(s>n-1) s=n-1;`），r 超上界时没被 clamp，还多一层越界写风险。
  - 正确版（14:58）把两段都改成 `if (r<0||r>n-1||s<0||s>n-1) continue;`，不再改循环变量。
- **代价**：连续两次 Unaccepted（14:50、14:56），约 8 分钟后 14:58 改对。
- **怎么避免**：
  1. **永远不要在 for 循环体里改循环变量**（`i`/`r`/`s`）。要 clamp 就先算到临时变量 `int nr = r<0?0:(r>n-1?n-1:r)`，用 `nr` 访问数组；或者更简单——越界就 `continue` 跳过，反正越界格子本来就不该处理。正确版就是 `if (r<0||r>n-1||s<0||s>n-1) continue;`。
  2. "火把"和"怪物"两段逻辑几乎一样时，把越界判断写成**同一个函数或同一个表达式**复制过去，别手写两遍——手写两遍就会漏分支（这次怪物段漏了 `r>n-1`）。
  3. TLE 不一定是算法错：循环变量被改导致重复扫描也是常见原因，卡住时先查"循环体里有没有动循环变量"。
