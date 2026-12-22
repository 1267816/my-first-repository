# 项目长期约定（ACM-ICPC）

## 题面抓取红线
- **不得在比赛开始前抓取/整理正赛题面**——这属于泄题。用户明确反对。
- 只处理已结束的比赛（如 2026 新生赛热身赛 `146042`，12-18；正赛 `133039` 12-19 开赛，赛前禁止碰题面）。
- 比赛题目页若需报名/邀请码才能看，不要试图绕过；已结束且公开的比赛才逐字提取。

## 用户口径（题面文档）
- 题面必须**逐字原文**，不得转述、改写题意。
- 公式用 LaTeX（`$...$`）；注意 `equation?tex` 值是 URL 编码，需 `urllib.parse.unquote`（`%5C`→`\`、`%20`→空格、`%7B`→`{`）。
- 文件名必须带年份；禁止 emoji；禁止无意义空格/空行。
- 样例在 `<table class="samples">` 的 `<pre>` 里，要单独提取。
- 先剥公式 img 再剥普通 img，否则公式会被当图片吞掉。

## 本机环境
- Windows 2560x1600，Edge 已登录牛客（UID `626346193`，牛客626346193号，暨南大学）。
- WorkBuddy 窗口会抢前台：本机鼠标操作要在同一进程内 `activate`+操作+截图，或写独立 ps1 直接调 Win32。技能脚本 `activate` 会执行 SW_RESTORE 把最大化窗口还原，要自己用 ShowWindow(3)。
- 牛客用户参赛历史接口：`/acm-heavy/acm/contest/profile/contest-joined-history?uid=<UID>`（参数是 `uid` 不是 `userId`）。
- 提交列表接口：`/acm-heavy/acm/contest/status-list?id=<CID>&page=<n>&size=50`（分页用 page+size，limit 无效）。
- 浏览器源码抓取：view-source 页 Ctrl+A/Ctrl+C，剪贴板读取脚本需 PowerShell `-STA`。
