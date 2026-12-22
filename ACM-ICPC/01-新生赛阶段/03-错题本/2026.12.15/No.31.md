# No.31｜P1177 【模板】排序

| 项 | 内容 |
| --- | --- |
| 题源 | 洛谷 P1177 【模板】排序，<https://www.luogu.com.cn/problem/P1177> |
| 通过情况 | 提交 2 次，第 2 次 Accepted（100 分） |
| 做题日期 | 2026-12-15 |
| 结果 | 第 1 次 Unaccepted（20 分，4 点 TLE），第 2 次答案正确 |

## 题目

> 洛谷 P1177 【模板】排序｜时间 1.00s｜内存 256.00MB｜难度：普及−｜CSP-J 必备模板赛｜<https://www.luogu.com.cn/problem/P1177>

### 题目描述

将读入的 n 个数从小到大排序后输出。

### 输入格式

第一行为一个正整数 n。第二行包含 n 个空格隔开的正整数。

### 输出格式

将给定的 n 个数从小到大输出，数之间空格隔开。

### 输入输出样例

输入 #1
```
5
4 2 4 5 1
```
输出 #1
```
1 2 4 4 5
```

### 说明/提示

n 最大到 10^5 级，a_i 在 int 范围内。

## 提交记录

### 提交1（R315581048，2026-12-15 19:54:17）

判题结果：Unaccepted，20 分。5 点中 4 点 TLE（各超时 1.20s）。用的是冒泡排序 O(n²)。

```c
#include <stdio.h>

int main(void) {
    int n;
    scanf("%d",&n);

    int a[n];
    int i,j;
    for (i=0;i<n;i++) {
        scanf("%d",&a[i]);
    }

    for (i=0;i<n-1;i++) {
        for (j=i+1;j<n;j++) {
            if (a[i]>a[j]) {
                int t=a[i];
                a[i]=a[j];
                a[j]=t;
            }
        }
    }

    for (i=0;i<n;i++) {
        printf("%d",a[i]);
        if (i<n-1) {
            printf(" ");
        }
    }

    return 0;
}
```

### 提交2（R315585078，2026-12-15 20:08:00）Accepted

判题结果：Accepted，100 分，全过。改用 `qsort`。

```c
#include <stdio.h>
#include <stdlib.h>

int cmp_int(const void *a,const void *b) {
    int x=*(const int*)a;
    int y=*(const int*)b;
    return (x>y)-(x<y);
}

int main(void) {
    int n;
    scanf("%d",&n);

    int a[n];
    int i;
    for (i=0;i<n;i++) {
        scanf("%d",&a[i]);
    }
    
    qsort(a,n,sizeof(a[0]),cmp_int);

    for (i=0;i<n;i++) {
        printf("%d",a[i]);
        if (i<n-1) {
            printf(" ");
        }
    }

    return 0;
}
```

## 复盘

- **错在哪**：用 O(n²) 的冒泡/选择排序（`for i / for j` 两两比较交换）。n 达 10^5 时要做约 5×10^9 次比较，1s 时限根本跑不完，4 个大点 TLE。小数据点（n 小）能过所以拿了 20 分。正确做法用 `qsort` O(n log n)。
- **代价**：80 分差距，14 分钟（19:54 → 20:08）后改对。
- **怎么避免**：
  1. 看到 n ≥ 10^4 的排序，直接用 `qsort`（C）/ `sort`（C++），不要手写 O(n²)；手写快排也行但模板题用标准库最稳。
  2. `qsort` 比较函数用 `return (x>y)-(x<y)`，避免 `x-y` 溢出；参数类型 `const void*`，内部强转 `const int*`。
  3. 判题 `TLE` 而非 WA：先想复杂度。n=10^5 + O(n²) 必 TLE，这是可预判的，不该交了才知道。
