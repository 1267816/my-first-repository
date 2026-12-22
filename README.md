# my-first-repository

计算机科学与技术专业大一学生的练习仓库，存放 C 语言课程练习、前端入门练习和 Markdown 笔记。

<!-- BEGIN AUTO-STATS:overview -->
仓库统计（自动生成于 2026-12-22）：C 语言练习 121 个 `.c` 文件 · 课程课件 30 份 · C 语言笔记 32 篇 · 前端练习 19 个 HTML · Markdown 笔记 2 份。
<!-- END AUTO-STATS:overview -->

## 目录

| 目录 | 内容 |
| --- | --- |
| `C-Learning/` | 翁恺《C 语言程序设计》入门（week1–8）与进阶（week9–14）两门课的课件、跟课代码、练习与笔记，14 周已全部跟完 |
| `front-end-practice/` | 暑假跟视频做的前端练习（HTML / CSS / JavaScript） |
| `Markdown-learning/` | Markdown 语法笔记与练习 |
| `Lyra-learning/` | UE5 Lyra 源码阅读与实操笔记：环境搭建、第1～7章的实验记录 |
| `ACM-ICPC/` | ACM / ICPC 竞赛的选拔信息与备赛计划 |
| `ai-workspace/` | AI 协作用的工作目录，以及维护本仓库文档的脚本 |
| `cpp-learning/` | 计划中的 C++ 学习目录，还没开工 |
| `UnrealEngine-learning/` | 计划中的虚幻引擎学习目录，还没开工 |

下面按目录列出概况，各目录的详细说明见该目录下的 `README.md`。

`cpp-learning/` 与 `UnrealEngine-learning/` 只是先留好的位置，还没排期、里面没有文件；
空目录 git 不跟踪，所以要等放进第一批代码或笔记时才会出现在提交里。

## C-Learning

<!-- BEGIN AUTO-STATS:c-learning -->
| 周目录 | `.c` 文件 | 课件 | 笔记 |
| --- | --- | --- | --- |
| week1 - 程序设计与C语言 | 2 | 3 | 3 |
| week2 - 计算 | 12 | 2 | 2 |
| week3 - 判断 | 16 | 2 | 2 |
| week4 - 循环 | 18 | 2 | 2 |
| week5 - 循环控制 | 15 | 3 | 2 |
| week6 - 数据类型 | 7 | 2 | 2 |
| week7 - 函数 | 7 | 2 | 2 |
| week8 - 数组 | 6 | 2 | 2 |
| week9 - 指针 | 14 | 2 | 3 |
| week10 - 字符串 | 7 | 2 | 2 |
| week11 - 结构类型 | 4 | 3 | 3 |
| week12 - 程序结构 | 3 | 3 | 3 |
| week13 - 文件 | 6 | 2 | 2 |
| week14 - 链表 | 1 | — | 2 |
| project-test | 3 | — | — |
<!-- END AUTO-STATS:c-learning -->

翁恺两门课合起来 14 周：入门 `week1`–`week8`（程序设计与C语言、计算、判断、循环、循环控制、
数据类型、函数、数组）、进阶 `week9`–`week14`（指针、字符串、结构类型、程序结构、文件、链表），
2026-11-03 全部跟完。课件 30 份、笔记 32 篇，跟课代码在每周的 `video/` 里（14 周都补上了；
第 13 周的 6 个程序和第 14 周的可变数组、链表是 **AI 按课件与笔记整理**的，文件头与 README 都标了）。

week1–week11 有 `practice/`，但目录不完全一样（`week12`、`week13` 只有 `docs/`、`video/`、`module/`、`note/`；
`week14` 连 `docs/` 也没有——进阶课链表那一节没找到课件；这三周都没有 `practice/`）：

- `weekN/docs/`：课程课件
- `weekN/video/`：跟着视频敲的程序
- `weekN/practice/homework/`：课后练习
- `weekN/practice/answer/`：例题解答，**只有 week2、week3、week4 还留着**——其余各周那个目录一直是空的，
  2026-11-03 删掉了：题目解法就以作业文件里的写法为准，对答案用 AI 过一遍即可，不再另存一份
- `weekN/module/`：自己整理的可复用代码模块
- `weekN/note/`：笔记

练习文件名对应题目编号，例如 `04-2.c` 是第 4 周第 2 题，同一题的另一种写法加 `.2`（如 `04-3.2.c`）。
课后作业题只到第 11 周（`11-0` 平面向量加法、
`11-1` 通讯录的录入与显示，两道都跑过样例）。编译方式与命名约定见 [`C-Learning/README.md`](C-Learning/README.md)。

### 关于删掉的 `week10 - ACLLib的基本图形函数`

这个目录是 2026-09-28 搭周次骨架时一起建的，一直只有 `.gitkeep` 占位、没有任何代码或笔记，
2026-11-03 跟第 10 周一起撤掉了（提交 `9856c75`）。理由不是“来不及做”，而是它不属于这门课的主线：

- ACLLib 不在 C 标准库里，是课程为“用窗口画图”另配的教具，那些函数只在课件给的运行环境里成立；
- 判题环境（牛客、洛谷）只跑标准 C 的控制台程序，画图函数一个也用不上，12 月新生赛与后面的
  算法、数据结构都碰不到它；
- 14 周主线从语法讲到链表，没有一处依赖画图。

以后真照着课件画一次图，按当天的编译器重新找配套的库就行，不必提前在仓库里占一个空目录。

### project-test

多文件工程的固定位置，目前有两个 Dev-C++ 工程：

| 工程 | 文件 | 内容 |
| --- | --- | --- |
| `max/` | `main.c` + `max.c` | 第 12 周讲的多文件大程序 |
| `list/` | `main.c` + `node.h` | 第 14 周 14.2 的链表（建链表、查找、删除、清空） |

单独拿出来放是因为路径：Dev-C++ 编译多文件工程时要求工程路径为纯英文，同样这个工程放在
`week12 - 程序结构/video/`、`week14 - 链表/video/` 下编不过，搬到 `C-Learning/project-test/` 就正常。
以后新建多文件工程一律放这个目录，跟课的单文件程序仍放各周 `video/`。

## front-end-practice

<!-- BEGIN AUTO-STATS:front-end -->
当前共 19 个 HTML 练习文件。编号 1–18 按学习顺序排列（`1.常见文本标签.html` … `18.flex弹性布局.html`）。另有 `html文件结构.html`。
配套文件：`css/` 下 1 个样式表，`js/` 下 2 个脚本。
<!-- END AUTO-STATS:front-end -->

用浏览器直接打开任意 `.html` 文件即可，不需要构建步骤；文件名开头的数字是学习顺序，
点号后面的部分是这一节的主题。详细说明见
[`front-end-practice/README.md`](front-end-practice/README.md)。

## Markdown-learning

<!-- BEGIN AUTO-STATS:markdown -->
笔记文件：`Markdown入门.md`、`photo_format.md`。配图：`photo_format.png`。
<!-- END AUTO-STATS:markdown -->

`Markdown入门.md` 是语法笔记兼练习，`photo_format.md` 记录图片语法。详细说明见
[`Markdown-learning/README.md`](Markdown-learning/README.md)。

## Lyra-learning

一边读 UE5 Lyra 的教程（教程放在本地 `D:\gamedev-club`，不在本仓库），一边动手做实验，
把结论和验证过程记在这里。目前七篇（第 5 章没有实验，所以没有 `05.md`）：

| 文件 | 内容 |
| --- | --- |
| `00.md` | 开发环境搭建：MinGW-w64、Visual Studio 2026、UE 缓存与虚拟内存、生成并编译 LyraStarterGame（429 个编译任务）、第 0 章两个实验的验证结果 |
| `01.md` | 第 1 章 对象世界与反射：宏、蓝图与资产的对应关系 |
| `02.md` | 第 2 章 GameMode 的存在端验证（纯蓝图） |
| `03.md` | 第 3 章 网络入门：服务器权威、属性复制、NetMode |
| `04.md` | 第 4 章 数据与资产：第一个实操是看引用链（Reference Viewer） |
| `06.md` | 第 6 章 Experience 与 GameFeature：核显降级设置、用 Override 换剧本（同一张地图换玩法） |
| `07.md` | 第 7 章 7-1：Add Components 往所有 LyraCharacter 注入组件，服务器与两个客户端实测 |

笔记只写结论与验证过程，不复制教程正文。引擎与工程都不在仓库里：引擎在 `D:\UE_5.8`，
Lyra 工程在 `D:\LyraStarterGame`，派生数据缓存重定向到 `D:\UnrealEngineCache`。

## 竞赛与学习路线

竞赛相关的内容集中在 [`ACM-ICPC/`](ACM-ICPC/README.md)：选拔流程与难度估算、九周备赛计划、
每日训练模板、易错清单、平台清单都在那里（`ACM-ICPC/01-新生赛阶段/01-备赛/10.5.md` 是原始建议记录）。
分阶段打勾清单见 [`ACM-ICPC/01-新生赛阶段/01-备赛/pre-competition-checklist.md`](ACM-ICPC/01-新生赛阶段/01-备赛/pre-competition-checklist.md)。

一句话版：为 **12 月的 ACM 程序设计新生赛**（个人赛、5 小时、约 12–13 题、牛客判题、罚时 20 分钟）
备赛。赛前只做两件事——基础算法（模拟、枚举、排序、前缀和、二分、双指针、贪心、基础数学）、
刷题（洛谷题单 + 牛客往届真题 + 每周 1 场 Codeforces）；原来还有第三件「C 语言语法收尾（翁恺 week8–14）」，
2026-11-03 跟完全 14 周之后这一项已经收口，不再占排期。
寒假之后进入数据结构与系统课，学校课程与考试周优先。

## 环境与约定

- C 语言：Dev-C++ 6.3（TDM-GCC 9.2）；源码以 UTF-8 保存，编译时加 `-fexec-charset=GBK`，
  以便 Windows 控制台正确显示中文
- C++ 与 UE：MinGW-w64（GCC 16.2，`C:\mingw64`）写日常 C/C++；Visual Studio 2026 用来编译 UE；
  引擎装在 `D:\UE_5.8`，Lyra 工程在 `D:\LyraStarterGame`
- 编辑器：VS Code（仓库自带 `my-first-repository.code-workspace`）；版本管理：Git + GitHub Desktop
- `.gitignore` 排除 `.exe`、`.o`、`.obj`、`.out` 等编译产物；课程课件与笔记的 PDF 保留在仓库里
- 多文件工程统一放 `C-Learning/project-test/`（Dev-C++ 要求工程路径为纯英文），原因见上面 C-Learning 一节
- 空目录中的 `.gitkeep` 是占位文件，用来让 git 保留该目录

## 说明

- 仓库中不含编译产物，克隆后需要自行编译 `.c` 文件
- 上面的统计区块由 [`ai-workspace/update_repo_stats.py`](ai-workspace/update_repo_stats.py)
  自动生成，不需要手动维护；提交前勾子会自动更新它们

## 联系

- GitHub：[@1267816](https://github.com/1267816)
- Email: 2587872607@qq.com