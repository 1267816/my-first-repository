# No.32｜P2241 统计方形（数据加强版）

| 项 | 内容 |
| --- | --- |
| 题源 | 洛谷 P2241 统计方形（数据加强版），<https://www.luogu.com.cn/problem/P2241> |
| 通过情况 | 提交 3 次，第 3 次 Accepted（100 分） |
| 做题日期 | 2026-12-15 |
| 结果 | 2 次 Unaccepted（40 分 TLE / 30 分 WA），20:49 答案正确 |

## 题目

> 洛谷 P2241 统计方形（数据加强版）｜时间 1.00s｜内存 125.00MB｜难度：普及−｜NOIP 1997 普及组｜<https://www.luogu.com.cn/problem/P2241>

### 题目描述

有一个 n×m 方格的棋盘，求其方格包含多少正方形、长方形（不包含正方形）。

### 输入格式

一行，两个正整数 n、m。

### 输出格式

一行，两个自然数，分别表示正方形数、长方形数（不含正方形）。

### 输入输出样例

输入 #1
```
2 3
```
输出 #1
```
8 10
```

### 说明/提示

数据加强版，n、m 较大，需要 O(n) 公式而非枚举。

## 提交记录

### 提交1（R315592483，2026-12-15 20:35:19）

判题结果：Unaccepted，40 分。6 点 TLE（各 1.20s），4 点 AC。四重循环枚举所有子矩形 O(n²m²)。

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n,m;
    scanf("%d %d",&n,&m);

    int rectangle=0;
    int square=0;
    int x1,y1,x2,y2;
    for (x1=0;x1<=n-1;x1++) {
        for (y1=0;y1<=m-1;y1++) {
            for (x2=x1+1;x2<=n;x2++) {
                for (y2=y1+1;y2<=m;y2++) {
                    if (abs(x1-x2)==abs(y1-y2)) {
                        square++;
                    } else {
                        rectangle++;
                    }
                }
            }
        }
    }

    printf("%d %d",square,rectangle);

    return 0;
}
```

### 提交2（R315596007，2026-12-15 20:47:52）

判题结果：Unaccepted，30 分。7 点 WA（`read -, expected 3` 等——输出了负号，int 溢出）。改用公式但 `total` 用 int。

```c
#include <stdio.h>
#include <stdlib.h>

int min(int m,int n) {
    int ret=m;
    if (n<m) {
        ret=n;
    }
    return ret;
}

int main(void) {
    int n,m;
    scanf("%d %d",&n,&m);

    long long total=n*(n+1)*m*(m+1)/4;   // 错误：右边先按 int 算再赋值，溢出
    long long square=0;

    int i;
    for (i=1;i<=min(n,m);i++) {
        square+=(long long)(n-i+1)*(long long)(m-i+1);
    }

    long long rectangle=total-square;

    printf("%lld %lld",square,rectangle);

    return 0;
}
```

### 提交3（R315596502，2026-12-15 20:49:37）Accepted

判题结果：Accepted，100 分，全过。唯一差异：`total` 右边第一项加 `(long long)` 强转。

```c
    long long total=(long long)n*(n+1)*m*(m+1)/4;   // 正确：先转 long long
```

## 复盘

- **错在哪**：两类独立错误。
1. **算法复杂度**（提交1）：四重循环枚举每个子矩形的左上角和右下角，O(n²m²)，n、m 一大 6 个点 TLE。正确做法用公式：正方形数 = Σ(i=1..min(n,m)) (n-i+1)(m-i+1)；总矩形数 = n(n+1)m(m+1)/4；长方形 = 总数 − 正方形。O(min(n,m))。
2. **整数溢出**（提交2）：`long long total = n*(n+1)*m*(m+1)/4;` 看着左边是 long long，但**右边四个 int 先相乘**，在赋给 long long 之前就已 int 溢出成负数（判题 `read -` 正是负号）。正确写法 `(long long)n*(n+1)*m*(m+1)/4`，让第一个操作数就把整个表达式提升为 long long。
- **代价**：14 分钟（20:35 → 20:49），3 次提交，40→30→100。
- **怎么避免**：
1. 枚举所有子矩形 O(n²m²) 必然 TLE，计数题先推公式，别硬枚举。
2. long long 强转要放在**表达式第一个操作数**上：`(long long)a*b*c`，不能只写在赋值左边——右边独立先算。
3. 输出出现负号/异常大数，第一反应查溢出；拿样例 `2 3 → 8 10` 手算验证公式后再交。
