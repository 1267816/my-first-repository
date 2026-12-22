# No.34｜B. Tee's Permutation

| 项 | 内容 |
| --- | --- |
| 题源 | 2025 暨南大学 ACM 大学生程序设计新生赛（牛客 ID `124802`），<https://ac.nowcoder.com/acm/contest/124802/B> |
| 通过情况 | 提交 4 次（13:10 / 13:16 / 13:17 / 14:37），最后一次 Accepted |
| 做题日期 | 2026-12-17（补做） |
| 结果 | 3 次 Wrong Answer，14:37 答案正确 |

## 题目

> 题面逐字摘录自 [`04-题面库/2025/2025-题面.md`](../../04-题面库/2025/2025-题面.md)（官方 PDF 逐字提取，LaTeX 保留原样）。

Input file: standard input
Output file: standard output
Time limit: $1 second$
Memory limit: $256 megabytes$
给定一个长度为 n($1 \leq n \leq 10^3$), 下标从 $1$ 开始编号的数组, 你可以对这个数组进行重新
排列。在你进行重新排列后, 这个数组将依次进行 n 次变换。对于第 i 次变换, 我们将 $a_i$
赋值为 $a_{i - 1} + a_i + a_{i + 1}$。在操作过程中, $a_0 = 0$, $a_{n + 1} = 0$。
例如：假设重新排列后的数组为：[$3$, $5$, $4$, $2$, $1$] 在进行第一次操作后, 数组变为 [$8$, $5$, $4$, $2$, $1$]；
在进行第二次操作后, 数组变为 [$8$, $17$, $4$, $2$, $1$]；在进行第三次操作后, 数组变为 [$8$, $17$, $23$, $2$, $1$]；
在进行第四次操作后, 数组变为 [$8$, $17$, $23$, $26$, $1$]；在进行第五次操作后, 数组变为 [$8$, $17$, $23$, $26$, $27$]。
现在你需要最大化 n 次操作结束后数组的和, 并输出这个和。
Input
第一行一个正整数 n($1 \leq n \leq 10^3$), 表示数组的长度。
第二行 n 个正整数 $a_i$($1 \leq a_i \leq 10^6$), 表示初始的数组。
Output
一个整数, 表示重新排列并进行 n 次操作后数组和的最大值。
Example
**样例**（官方 PDF 双栏表格精确还原）

输入：
```
5
1  2 3 4 5
```

输出：
```
101
```

Note
我们可以将数组重新排列为 [$3$, $5$, $4$, $2$, $1$], 此时数组的和为 $8 + 17 + 23 + 26 + 27$ =
$101$, 可以证明, $101$ 是可能达到的最大值。
## 提交记录

> 提交数据来自牛客比赛页「只看我的提交」（用户 牛客626346193号），代码来自各提交详情页 `<pre class="prettyprint">` 原文，一字未改。

### 提交1（运行ID 86013735，2026-12-17 13:10:50）答案错误

判题结果：答案错误。数组下标整体错位：主循环用 `for(i=1;i<=n-1;i++)` 且赋值为 `b[i+1]=a[j]`，等价于把 a1 挤掉、末尾多写一位。这就是当时说的「a1 处理出问题」。

```c
#include <stdio.h>
#include <stdlib.h>

int cmp_int(const void *a,const void *b) {
    int x=*(const int *)a;
    int y=*(const int *)b;
    return (x>y)-(x<y);
}

int main(void) {
    int n;

    scanf("%d",&n);
    
    int a[n+1];
    
    a[0]=0;
    int i;
    for (i=1;i<=n;i++) {
        scanf("%d",&a[i]);
    }

    qsort(a,n+1,sizeof(a[0]),cmp_int);
    
    int b[n+1];
    int j=n;
    int flag=0;
    b[0]=0;
    for (i=1;i<=n-1;i++) {
        if (n+3>2*i) {
            b[i+1]=a[j];
            j--;
        } else {
            if (flag==0) {
                b[1]=a[j];
                j--;
                flag=1;
            }
            b[i+1]=a[j];
            j--;
        }
    }
    
//     //test
//     for (i=1;i<=n;i++) {
//         printf("%d",b[i]);
//         printf(" ");
//     }
    
    long long result=0;
    result+=(long long)n*b[1];
    for (i=2;i<=n;i++) {
        result+=(long long)(2*n+3-2*i)*b[i];
    }
    
    printf("%lld",result);
    
    return 0;
}
```
### 提交2（运行ID 86013752，2026-12-17 13:16:07）答案错误

判题结果：答案错误。修正下标：循环改 `i<=n`、赋值改 `b[i]=a[j]`；但保留了调试输出（`//test` 段打印 a[] 和 b[]）。

```c
#include <stdio.h>
#include <stdlib.h>

int cmp_int(const void *a,const void *b) {
    int x=*(const int *)a;
    int y=*(const int *)b;
    return (x>y)-(x<y);
}

int main(void) {
    int n;

    scanf("%d",&n);
    
    int a[n+1];
    
    a[0]=0;
    int i;
    for (i=1;i<=n;i++) {
        scanf("%d",&a[i]);
    }

    qsort(a,n+1,sizeof(a[0]),cmp_int);
    
    //test
    for (i=1;i<=n;i++) {
        printf("%d",a[i]);
        printf(" ");
    }
    printf("\n");
    
    int b[n+1];
    int j=n;
    int flag=0;
    b[0]=0;
    for (i=2;i<=n;i++) {
        if (n+3>2*i) {
            b[i]=a[j];
            j--;
        } else {
            if (flag==0) {
                b[1]=a[j];
                j--;
                flag=1;
            }
            b[i]=a[j];
            j--;
        }
    }
    
    //test
    for (i=1;i<=n;i++) {
        printf("%d",b[i]);
        printf(" ");
    }
    printf("\n");
    
    long long result=0;
    result+=(long long)n*b[1];
    for (i=2;i<=n;i++) {
        result+=(long long)(2*n+3-2*i)*b[i];
    }
    
    printf("%lld",result);
    
    return 0;
}
```
### 提交3（运行ID 86013753，2026-12-17 13:17:04）答案错误

判题结果：答案错误。只把两处调试输出注释掉——这就是当时说的「忘记把测试代码删掉了」（上一 WA 的直接原因）。主算法至此已正确，但 n=1、n=2 未处理。

```c
#include <stdio.h>
#include <stdlib.h>

int cmp_int(const void *a,const void *b) {
    int x=*(const int *)a;
    int y=*(const int *)b;
    return (x>y)-(x<y);
}

int main(void) {
    int n;

    scanf("%d",&n);
    
    int a[n+1];
    
    a[0]=0;
    int i;
    for (i=1;i<=n;i++) {
        scanf("%d",&a[i]);
    }

    qsort(a,n+1,sizeof(a[0]),cmp_int);
    
//     //test
//     for (i=1;i<=n;i++) {
//         printf("%d",a[i]);
//         printf(" ");
//     }
//     printf("\n");
    
    int b[n+1];
    int j=n;
    int flag=0;
    b[0]=0;
    for (i=2;i<=n;i++) {
        if (n+3>2*i) {
            b[i]=a[j];
            j--;
        } else {
            if (flag==0) {
                b[1]=a[j];
                j--;
                flag=1;
            }
            b[i]=a[j];
            j--;
        }
    }
    
//     //test
//     for (i=1;i<=n;i++) {
//         printf("%d",b[i]);
//         printf(" ");
//     }
//     printf("\n");
    
    long long result=0;
    result+=(long long)n*b[1];
    for (i=2;i<=n;i++) {
        result+=(long long)(2*n+3-2*i)*b[i];
    }
    
    printf("%lld",result);
    
    return 0;
}
```
### 提交4（运行ID 86014030，2026-12-17 14:37:14）答案正确

判题结果：答案正确。增加 n=1、n=2 特判，并把 `(long long)(2*n+3-2*i)*b[i]` 改成 `(long long)(2*n+3-2*i)*(long long)b[i]`（连 b[i] 也强转，防 int 相乘溢出）。

```c
#include <stdio.h>
#include <stdlib.h>

int cmp_int(const void *a,const void *b) {
    int x=*(const int *)a;
    int y=*(const int *)b;
    return (x>y)-(x<y);
}

int main(void) {
    int n;

    scanf("%d",&n);
    
    int a[n+1];
    
    a[0]=0;
    int i;
    for (i=1;i<=n;i++) {
        scanf("%d",&a[i]);
    }

    qsort(a,n+1,sizeof(a[0]),cmp_int);
    
//     //test
//     for (i=1;i<=n;i++) {
//         printf("%d",a[i]);
//         printf(" ");
//     }
//     printf("\n");
    
    int b[n+1];
    int j=n;
    int flag=0;
    b[0]=0;
    if (n==1) {
        b[1]=a[1];
    } else if (n==2) {
        b[1]=a[1];
        b[2]=a[2];
    } else {
        for (i=2;i<=n;i++) {
            if (n+3>2*i) {
                b[i]=a[j];
                j--;
            } else {
                if (flag==0) {
                    b[1]=a[j];
                    j--;
                    flag=1;
                }
                b[i]=a[j];
                j--;
            }
        }
    }    
    
//     //test
//     for (i=1;i<=n;i++) {
//         printf("%d",b[i]);
//         printf(" ");
//     }
//     printf("\n");
    
    long long result=0;
    result+=(long long)n*b[1];
    for (i=2;i<=n;i++) {
        result+=(long long)(2*n+3-2*i)*(long long)b[i];
    }
    
    printf("%lld",result);
    
    return 0;
}
```
## 复盘

- **错在哪（三类，按提交顺序）**：
  1. **下标错位**（提交1）：循环 `i<=n-1` 配 `b[i+1]=a[j]`，导致 a1 从未被放入 b[]。`n` 个位置只处理了 `n-1` 个。
  2. **残留调试代码**（提交2）：修正下标后仍 `printf` 出 a[]、b[] 两行，格式不符直接 WA。与算法无关，纯手误。
  3. **小规模边界**（提交3）：`n=1`、`n=2` 没进主循环逻辑，答案错。提交4 用显式特判解决。
- **代价**：13:10 → 14:37，卡 87 分钟；中途 13:59 转去做 K 题，14:37 回头 AC。3 次错提交按牛客规则贡献 60 分钟罚时。
- **怎么避免**：
  1. 数组从 1 开始编号时，写完后手验 n=1：`a[1]` 是否真的进了结果数组？循环上界与赋值下标要成对检查。
  2. 提交前搜索 `test` / `debug` / 多余的 `printf`，全部删掉或注释——这次白丢一次 WA。
  3. 主算法对了还通过率不到 100%，剩下就是边界：n 的最小值（1、2）、全相同、极端排列，逐个手算。
