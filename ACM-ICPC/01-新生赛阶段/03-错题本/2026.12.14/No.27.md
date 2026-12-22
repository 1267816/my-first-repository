# No.27｜P1125 [NOIP 2008 提高组] 笨小猴

| 项 | 内容 |
| --- | --- |
| 题源 | 洛谷 P1125 [NOIP 2008 提高组] 笨小猴，<https://www.luogu.com.cn/problem/P1125> |
| 通过情况 | 提交 2 次，第 2 次 Accepted（100 分） |
| 做题日期 | 2026-12-14 |
| 结果 | 第 1 次 Unaccepted（80 分，#7 #9 WA），第 2 次答案正确 |

## 题目

> 洛谷 P1125 [NOIP 2008 提高组] 笨小猴｜时间 1.00s｜内存 125.00MB｜难度：普及−｜<https://www.luogu.com.cn/problem/P1125>

### 题目描述

笨小猴的词汇量很小。对单词，设出现次数最多的字母次数为 maxn，出现次数最少的字母次数为 minn。若 maxn−minn 是质数，则是 Lucky Word。

### 输入格式

一个单词，只含小写字母，长度小于 100。

### 输出格式

两行。第一行：Lucky Word 输出 `Lucky Word`，否则 `No Answer`。第二行：Lucky Word 输出 maxn−minn 的值，否则 `0`。

### 输入输出样例

输入 #1
```
error
```
输出 #1
```
Lucky Word
2
```
输入 #2
```
olympic
```
输出 #2
```
No Answer
0
```

### 说明/提示

（本处原题面错误已修正）noip2008 提高第一题。

## 提交记录

### 提交1（R315491234，2026-12-14 23:10:44）

判题结果：Unaccepted，80 分。10 个测试点中 #7 WA（`read L, expected N`）、#9 WA（`read N, expected L`），其余 AC。

```c
#include <stdio.h>
#include <string.h>

int isprime(int n) {
    int ret=1;
    int i;
    if (n==1||n==0) {
        ret=0;
    }
    for (i=2;i*i<=n;i++) {
        if (n%i==0) {
            ret=0;
            break;
        }
    }
    return ret;
}

int main(void) {
    char a[105];
    int cnt[26]={0};

    scanf("%s",a);
    int len=strlen(a);
    int i;

    for (i=0;i<len;i++) {
        cnt[a[i]-'a']++;
    }

    int maxn=1;
    int minn=1;
    for (i=1;i<26;i++) {
        if (cnt[i]>maxn) {
            maxn=cnt[i];
        }
        if (cnt[i]<minn&&cnt[i]>=1) {
            minn=cnt[i];
        }
    }

    int res=maxn-minn;
    if (isprime(res)) {
        printf("Lucky Word\n");
        printf("%d",res);
    } else {
        printf("No Answer\n");
        printf("0");
    }

    return 0;
}
```

### 提交2（R315491480，2026-12-14 23:13:28）Accepted

判题结果：Accepted，100 分，全过。关键差异：

```c
    int maxn=1;
    int minn=200;                 // 原为 1
    for (i=0;i<26;i++) {          // 原为 i=1
        if (cnt[i]>=1) {
            if (cnt[i]>maxn) maxn=cnt[i];
            if (cnt[i]<minn) minn=cnt[i];   // 原为 if(cnt[i]<minn&&cnt[i]>=1)
        }
    }
```

## 复盘

- **错在哪**：`minn` 初值设成了 1（`int minn=1`），且更新条件 `cnt[i]<minn&&cnt[i]>=1` 要求严格小于 1——但 cnt 是整数且 ≥1，永远不满足 `cnt<1`，所以 minn 永远卡在 1。当单词中出现次数最少的字母次数 ≥2 时（如 `olympic` 里各字母都只出现 1 次……但某些测试点最少次数是 2+），minn 应为 2 却算成 1，maxn−minn 偏大 1，质数判断翻转。判题 #7 `read L expected N`、#9 `read N expected L` 正是 Lucky/No Answer 两个方向都被翻错。
- **代价**：80 分，3 分钟（23:10 → 23:13）后改对。
- **怎么避免**：
  1. 求最小值，初值必须设成大于所有可能取值（这里 `minn=200`），不能用 1 这种恰好合法的值；求最大值初值设 0 或小负数。
  2. 更新条件别叠自相矛盾的限制：`cnt<minn && cnt>=1` 在 minn=1 时永远假。用干净初值后条件只需 `cnt<minn`。
  3. 遍历从 `i=0` 开始——`i=1` 会漏掉字母 `a`，这也是隐患。
  4. 写完拿两个样例（一个"差是质数"、一个"差非质数"）手算验证 Lucky/No Answer 分支。
