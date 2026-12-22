# No.38｜A. Tee's Round

| 项 | 内容 |
| --- | --- |
| 题源 | 2024 暨南大学 ACM 程序设计新生赛（牛客 ID `97395`），<https://ac.nowcoder.com/acm/contest/97395/A> |
| 做题日期 | 2026-12-18（补做，非比赛当日；所有分钟记录向下取整） |
| 提交 | 2 次：3min Wrong Answer → 4min 答案正确 |
| 结果 | 一次 WA 后 AC，因没看到要用 `long long` |

## 题目

> 题面逐字摘录自 [`04-题面库/2024/2024-题面.md`](../../04-题面库/2024/2024-题面.md)。

## Problem A. Tee's Round

**Time limit: 1 second · Memory limit: 512 MB**

（题面见上方链接文件原文。核心：多组数据，每组给定 $a,b$，判断 $a$ 能否被 $b$ 整除，输出 `Yes`/`No`。数据范围到 $10^{18}$ 级别，**必须用 `long long`**。）

## 提交记录

> 提交列表来自牛客比赛页「只看我的提交」（用户 牛客626346193号）；代码来自每个提交详情页 `<pre class="prettyprint">` 原文，**一字未改**。

### 提交1（运行ID 86016668，20:49:46，约 3min）答案错误

判题结果：答案错误。变量 `a,b` 声明为 `int`，`scanf` 用 `%d`，$a$ 超出 `int` 范围即溢出。

```c
#include <stdio.h>

int main(void) {
    int t;
    int T;
    scanf("%d",&t);
    
    for (T=0;T<t;T++) {
        int a,b;
        scanf("%d %d",&a,&b);
        if (a%b==0) {
            printf("Yes");
        } else {
            printf("No");
        }
        if (T<t-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```

### 提交2（运行ID 86016672，20:50:30，约 4min）答案正确

判题结果：答案正确。与提交1 唯一差异：`a,b` 改成 `long long`，`scanf` 改成 `%lld`。

```c
#include <stdio.h>

int main(void) {
    int t;
    int T;
    scanf("%d",&t);
    
    for (T=0;T<t;T++) {
        long long a,b;
        scanf("%lld %lld",&a,&b);
        if (a%b==0) {
            printf("Yes");
        } else {
            printf("No");
        }
        if (T<t-1) {
            printf("\n");
        }
    }
    
    return 0;
}
```

## 复盘

- **错在哪**：数据范围没看清。`int` 上限约 $2.1\times10^9$，题面 $a$ 可达 $10^{18}$，读入即截断，`a%b` 自然错。
- **代价**：3min WA，4min AC，1 次错提交 = 20 分钟罚时。
- **怎么避免**：开赛扫题时把「范围→类型」写进题旁——看到 $10^{18}$ 立刻标 `long long`。`scanf` 的 `%d`/`%lld` 和变量类型必须成对检查；`printf` 同步用 `%lld`。
