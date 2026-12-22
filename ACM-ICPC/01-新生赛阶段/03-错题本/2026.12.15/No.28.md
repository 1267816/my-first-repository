# No.28｜P1205 [USACO1.2] 方块转换 Transformations

| 项 | 内容 |
| --- | --- |
| 题源 | 洛谷 P1205 [USACO1.2] 方块转换 Transformations，<https://www.luogu.com.cn/problem/P1205> |
| 通过情况 | 提交 2 次，第 2 次 Accepted（100 分） |
| 做题日期 | 2026-12-15 |
| 结果 | 第 1 次 Unaccepted（90 分，2 个 WA），第 2 次答案正确 |

## 题目

> 洛谷 P1205 [USACO1.2] 方块转换 Transformations｜时间 1.00s｜内存 125.00MB｜难度：普及｜<https://www.luogu.com.cn/problem/P1205>

### 题目描述

一块 n×n 的正方形黑白瓦片图案要转换成新图案。找出将原始图案按以下转换方法变成新图案的最小方式：

- 转 90：顺时针转 90°。
- 转 180：顺时针转 180°。
- 转 270：顺时针转 270°。
- 反射：水平方向翻转（以中央铅垂线为轴镜像）。
- 组合：水平翻转后再按某种旋转。
- 不改变：原图案不变。
- 无效转换：无法用以上方法得到。

若有多种可用，选序号最小的。只使用上述 7 种中的一个步骤。

### 输入格式

第一行正整数 n。接着 n 行，每行 n 个字符（`@` 或 `-`）表示初始图案。再 n 行表示目标图案。

### 输出格式

单独一行，1–7 之间的数字，表示转换方法。

### 输入输出样例

输入 #1
```
3
@-@
---
@@-
@-@
@--
--@
```
输出 #1
```
1
```

### 说明/提示

题目翻译来自 NOCOW，USACO Training Section 1.2。

## 提交记录

### 提交1（R315525244，2026-12-15 14:53:27）

判题结果：Unaccepted，90 分。20 个测试点中 2 个 WA（`read 7, expected 4`、`read 7, expected 5`），说明组合变换（情形 5）漏判，落到无效转换 7。

```c
#include <stdio.h>

int check(int n,char r[][n],char e[][n]) {
    int i,j;
    int ret=1;
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            if (r[i][j]!=e[i][j]) {
                ret=0;
                break;
            }
        }
    }
    return ret;
}

void copy(int n,char t[][n],char r[][n]) {
    int i,j;
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            t[i][j]=r[i][j];
        }
    }
}

void rotate90(int n,char s[][n],char r[][n]) {
    int i,j;
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            r[j][n-1-i]=s[i][j];
        }
    }
}

void rotate180(int n,char s[][n],char r[][n]) {
    int i,j;
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            r[n-1-i][n-1-j]=s[i][j];
        }
    }
}

void rotate270(int n,char s[][n],char r[][n]) {
    int i,j;
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            r[n-1-j][i]=s[i][j];
        }
    }
}

void reflect(int n,char s[][n],char r[][n]) {
    int i,j;
    for (i=0;i<n;i++) {
        for (j=0;j<n;j++) {
            r[i][n-1-j]=s[i][j];
        }
    }
}

int main(void) {
    int n;
    scanf("%d",&n);

    char s[n][n]; // start
    char e[n][n]; // end
    char t[n][n]; // temp
    char r[n][n]; // result
    int i,j;
    for (i=0;i<n;i++) {
        scanf("%s",s[i]);
    }
    for (i=0;i<n;i++) {
        scanf("%s",e[i]);
    }

    int ok=0;

    // case1
    rotate90(n,s,r);
    if (check(n,r,e)==1) {
        printf("1");
        ok=1;
    }

    // case2
    if (ok==0) {
        rotate180(n,s,r);
        if (check(n,r,e)==1) {
            printf("2");
            ok=1;
        }
    }

    // case3
    if (ok==0) {
        rotate270(n,s,r);
        if (check(n,r,e)==1) {
            printf("3");
            ok=1;
        }
    }

    // case4
    if (ok==0) {
        reflect(n,s,r);
        if (check(n,r,e)==1) {
            printf("4");
            ok=1;
        }
    }

    // case5
    if (ok==0) {
        reflect(n,s,r);
        copy(n,t,r);
        rotate90(n,t,r);
        if (check(n,r,e)==1) {
            printf("5");
            ok=1;
        }
        
        reflect(n,s,r);
        copy(n,t,r);
        rotate180(n,t,r);
        if (check(n,r,e)==1) {
            printf("5");
            ok=1;
        }
        
        reflect(n,s,r);
        copy(n,t,r);
        rotate270(n,t,r);
        if (check(n,r,e)==1) {
            printf("5");
            ok=1;
        }
    }

    // case6
    if (ok==0) {
        copy(n,r,s);
        if (check(n,r,e)==1) {
            printf("6");
            ok=1;
        }
    }

    // case7
    if (ok==0) {
        printf("7");
    }

    return 0;
}
```

### 提交2（R315525767，2026-12-15 14:58:03）Accepted

判题结果：Accepted，100 分，全过。唯一差异是所有二维数组第二维从 `[n]` 改成 `[n+1]`：

```c
int check(int n,char r[][n+1],char e[][n+1])   // 原 [][n]
char s[n+1][n+1], e[n+1][n+1], t[n+1][n+1], r[n+1][n+1];   // 原 [n][n]
```

## 复盘

- **错在哪**：数组第二维开成了 `n`，但用 `scanf("%s", s[i])` 读每行 n 个字符时，字符串结尾还要写 `'\0'`，需要 n+1 个位置。`char s[n][n]` 只有 n 列，第 n 个字符写完后再写结束符就越界，踩到相邻行的内存，导致图案数据被破坏。判题 `read 7, expected 4/5` 说明部分变换比对失败、落到"无效转换 7"——正是越界污染了棋盘内容。正确版把所有数组第二维改为 `n+1`，给 `'\0'` 留位。
- **代价**：90 分，5 分钟（14:53 → 14:58）后改对。
- **怎么避免**：
  1. 用 `scanf("%s")` 读长度为 n 的字符串，字符数组至少要 `n+1`（结束符）；用 `%s` 读 n 行到二维 `char a[N][n]`，第二维就是 `n+1`。
  2. 或者改用 `for (j=0;j<n;j++) scanf(" %c", &a[i][j])` 逐字符读，`[n][n]` 就够，且不写结束符。
  3. 这类越界不一定崩溃，而是静默改坏相邻数据、答案偶发错误——比直接 RE 更难查。看到"大部分点过、个别点答案诡异"，优先怀疑数组越界。
