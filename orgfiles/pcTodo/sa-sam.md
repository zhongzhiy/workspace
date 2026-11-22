既然你已经理解了 SA 的核心思想，我建议你开始接触真正的竞赛题了。

我从 CSES、Codeforces、AtCoder、SPOJ 和省选真题里挑了 10 道，按照学习价值和难度排序。

重点不是把 10 道题都做完，而是学会识别以下几类转换：

- SA：把子串问题变成后缀排序、LCP 区间问题。
- SAM：把子串问题变成状态统计、`occ`、`len`、`link` 的运算。
- 组合题：SA / SAM 提供字符串信息，再结合二分、单调栈、DP、差分等算法。

## 第一组：基础模板变形

这五道题最适合你目前的水平。

1\. [CSES Distinct Substrings](https://cses.fi/problemset/task/2105?utm_source=chatgpt.com)

入门 · SA / SAM

题意： 给定一个字符串，求本质不同的非空子串数量。

思路： 这是刚刚学过的公式题。

SA：

\\[ ans=\frac{n(n+1)}2-\sum_i lcp[i] \\]

SAM：

\\[ ans=\sum\_{v\ne root}(len[v]-len[link[v]]) \\]

建议：用 SA 和 SAM 各写一次，确保模板没问题。

2\. [CSES Repeating Substring](https://cses.fi/problemset/task/2106?utm_source=chatgpt.com)

入门 · SA

题意： 求出现至少两次的最长子串。注意不仅要输出长度，还要输出子串本身。

核心想法：

\\[ L=\max_i lcp[i] \\]

找到使 `lcp[i]` 最大的位置 `i`，输出：

```
s.substr(sa[i], lcp[i])
```

容易忽略的细节：如果不存在重复的非空子串，输出 `-1`。

[image](https://www.google.com/s2/favicons?domain=https://cses.fi\&sz=32)

Repeating Substring



3\. [CSES Counting Patterns](https://cses.fi/problemset/task/2103?utm_source=chatgpt.com)

基础 · SAM

题意： 给定主串 \\(S\\)，多次询问字符串 \\(T_i\\) 在 \\(S\\) 中出现的次数。

核心想法：

如果每次都用 KMP 匹配，整体可能很慢。

可以对主串建立一次 SAM：

1. 构建 SAM。
2. 计算各状态 `occ`。
3. 每次查询从根节点沿 `next` 走。
4. 无法转移则答案为 0；否则答案就是终点状态的 `occ`。

复杂度：

\\[ O(|S|+\sum |T_i|) \\]

关键：理解为什么同一个 SAM 状态表示的不同子串，出现次数相同。

4\. [SPOJ LCS - Longest Common Substring](https://www.spoj.com/problems/LCS/?utm_source=chatgpt.com)

基础 · SAM

题意： 给定两个字符串 \\(S,T\\)，求它们最长公共连续子串的长度。

核心想法：

对 \\(S\\) 建 SAM，扫描 \\(T\\)。

扫描过程中维护当前能够匹配的最长后缀长度。如果不能继续匹配，就沿 suffix link 回退。

不要和「最长公共子序列」混淆。

这道题能检验你是否真的理解 `next` 与 `link` 的作用。

5\. [洛谷 P3804 - 后缀自动机](https://www.luogu.com.cn/problem/P3804?utm_source=chatgpt.com)

基础+ · SAM

题意： 对所有至少出现两次的非空子串 \\(T\\)，最大化：

\\[ |T|\times \operatorname{occ}(T) \\]

关键观察：

同一状态 `v` 表示的所有子串：

- 出现次数相同，都是 `occ[v]`。
- 长度不同，最长为 `len[v]`。

既然 `occ[v]` 固定，为了使乘积最大，显然应该选择最长的那个。

所以：

\\[ \boxed{ans=\max\_{occ[v]\ge2}len[v]\cdot occ[v]} \\]

在已有 SAM 模板基础上，核心只需要：

```
sam.buildOccurrence();

long long ans = 0;

for (auto &v : sam.st) {
    if (v.occ >= 2)
        ans = max(ans, 1LL * v.len * v.occ);
}
```

这题非常值得做，因为它展示了一个常见套路：对同一个 SAM 状态代表的一批子串，只需要考虑其中的最长者。

## 第二组：真正需要思维转换的竞赛题

下面的题目不再只是套公式，而是要把题意转换成 SA 或 SAM 能处理的信息。

6\. [AtCoder ABC141 E - Who Says a Pun?](https://atcoder.jp/contests/abc141/tasks/abc141_e?lang=en\&utm_source=chatgpt.com)

中等 · SA + 二分

题意： 求一个最长的子串，使得它在原串中出现至少两次，并且两次出现不能重叠。

例如：

```
ababa
```

`aba` 出现两次，但是：

```
ababa
^^^

ababa
  ^^^
```

它们重叠了，所以答案是 2，子串可以是 `ab`。

核心难点： 这题不能直接使用 `max(lcp)`。

考虑二分答案长度 \\(L\\)。

我们需要判断是否存在两个后缀，它们：

\\[ LCP(suf_x,suf_y)\ge L \\]

同时满足：

\\[ |x-y|\ge L \\]

前一个条件表示长度 \\(L\\) 的子串相同，后一个条件确保不重叠。

利用 SA：

- 按字典序扫描后缀。
- 把相邻 `lcp[i] >= L` 的后缀分成一组。
- 维护组内最小和最大的 `sa`。
- 如果 `max(sa)-min(sa) >= L`，则当前 \\(L\\) 可行。

赛场启发： 出现「相同子串 + 出现位置限制」，可以考虑 SA 的 LCP 分组，再维护组内位置的最值。

注意本题原始限制 \\(N\le5000\\)，实际上也可以用 \\(O(n^2)\\) 的做法。

[image](https://www.google.com/s2/favicons?domain=https://atcoder.jp\&sz=32)

Who Says a Pun?



7\. [CSES Substring Order I](https://cses.fi/problemset/task/2108?utm_source=chatgpt.com)

中等 · SA + 前缀和

题意： 求字典序第 \\(k\\) 小的本质不同子串。

我尤其推荐你做这题，因为它直接利用你刚刚理解的 SA 性质。

考虑：

```
s = banana
```

对后缀排序后：

| 后缀     | 新增不同子串          |
| ------ | --------------- |
| a      | a               |
| ana    | an, ana         |
| anana  | anan, anana     |
| banana | b, ba, ban, ... |
| na     | n, na           |
| nana   | nan, nana       |

你会发现一个神奇的事实：

按照 SA 顺序处理后缀，并将每个后缀新增的子串按长度从小到大列出，得到的序列恰好按字典序排列。

这意味着我们不需要真的存储所有子串！

每个后缀贡献：

\\[ cnt[i]=n-sa[i]-lcp[i] \\]

先计算前缀和：

\\[ sum[i]=\sum\_{j=0}^{i}cnt[j] \\]

再二分找到第 \\(k\\) 个子串来自哪个后缀。

赛场启发： 遇到字典序第 \\(k\\) 小问题，可以考虑先将对象分成有序的块，再通过「块大小 + 前缀和」定位答案。

8\. [CSES Substring Distribution](https://cses.fi/problemset/task/2110?utm_source=chatgpt.com)

中等 · SA/SAM + 差分

题意： 对所有 \\(L=1,2,\ldots,n\\)，输出长度恰好为 \\(L\\) 的不同子串数量。

比如：

```
s = abab
```

答案：

```
2 2 2 1
```

核心想法：

想起 SAM 的长度区间公式：

\\[ [len[link[v]]+1,\ len[v]] \\]

一个状态在这个区间的每个长度上，恰好贡献一个不同子串。

所以，我们只要对每个状态执行区间加一。

直接使用差分：

```
int l = sam.st[sam.st[v].link].len + 1;
int r = sam.st[v].len;

diff[l]++;
diff[r + 1]--;
```

最后求差分数组前缀和即可。

SA 也有完全类似的解法：第 `i` 个后缀在长度区间 `[lcp[i]+1, n-sa[i]]` 内，每个长度恰好贡献一个新子串。

赛场启发： 当你发现一个状态或后缀对一段连续的长度都有贡献，立刻考虑差分。

9\. [Codeforces 271D - Good Substrings](https://codeforces.com/problemset/problem/271/D?locale=en\&utm_source=chatgpt.com)

中等+ · SAM + 双指针

题意： 26 个字母分别被标记为好字符或坏字符。求包含不超过 \\(k\\) 个坏字符的本质不同子串数量。

核心想法：

如果没有「至多 \\(k\\) 个坏字符」这个限制，直接统计所有不同子串即可。

但现在，每个新增子串还必须满足坏字符数量限制。

考虑从左到右构建 SAM，并使用双指针维护：

\\[ L_i=\text{以位置 i 结尾，最多包含 k 个坏字符的最长子串长度} \\]

每加入一个新字符，SAM 新增的不同子串对应长度：

\\[ [len[link[cur]]+1,\ len[cur]] \\]

而合法子串的长度不能超过 \\(L_i\\)。

因此本次新增的合法不同子串数量为：

\\[ \boxed{ \max(0,\min(len[cur],L_i)-len[link[cur]]) } \\]

赛场启发： SAM 每次追加一个字符时，新增不同子串的长度区间是连续的。如果题目额外要求长度上界，可以尝试截取这个区间。

不过原题 \\(n\le1500\\)，也可以使用 \\(O(n^2)\\) 枚举加 Trie 去重。

[image](https://www.google.com/s2/favicons?domain=https://codeforces.com\&sz=32)

Codeforces



10\. [洛谷 P4070 - \[SDOI2016\] 生成魔咒](https://www.luogu.com.cn/problem/P4070?utm_source=chatgpt.com)

提高 · 在线 SAM

题意： 初始为空串，每次在末尾加入一个字符，每次加入后，输出当前不同子串数量。

核心想法：

这题的关键是：

> 一个字符加入之后，会产生多少个此前不存在的新子串？

对 SAM 来说，每次插入新字符，创建状态 `cur`，本次新增不同子串数量就是：

\\[ \boxed{len[cur]-len[link[cur]]} \\]

因此：

```
sam.extend(c);

int cur = sam.last;

ans += sam.st[cur].len
     - sam.st[sam.st[cur].link].len;

cout << ans << '\n';
```

注意：原题字符实际上是可达 \\(10^9\\) 的整数，不能直接使用之前的 `next[26]` 模板，需要修改转移存储方式。

赛场启发： 只在末尾追加字符，并且每次询问不同子串数量，是非常典型的在线 SAM 信号。

## 第三组：两道值得认识的高阶真题

下面两道暂时不用强求独立 AC，但很值得知道它们是怎么利用 SA/SAM 的。

[Codeforces 235C - Cyclical Quest](https://codeforces.com/problemset/problem/235/C?locale=en\&utm_source=chatgpt.com)

进阶

循环同构 + SAM

给定主串 \\(S\\)，每次给出 \\(T\\)，统计 \\(S\\) 中有多少个子串等于 \\(T\\) 的某个循环位移。

最关键的转换：

\\[ T \text{ 的所有循环位移} = T+T\text{ 中长度为 }|T|\text{ 的窗口} \\]

对 \\(S\\) 建 SAM，扫描 `T+T`，将匹配成功的不同循环位移对应的 `occ` 累加。注意重复的循环位移必须去重。

[AtCoder ABC213 F - Common Prefixes](https://atcoder.jp/contests/abc213/tasks/abc213_f?utm_source=chatgpt.com)

进阶

SA + LCP + 单调栈

对每个后缀，求它与所有后缀的 LCP 长度之和。

它利用：

\\[ LCP(sa[i],sa[j]) =\min\_{i\<k\le j}lcp[k]\quad(i\<j) \\]

因此把字符串问题变成「大量区间最小值的总和」，再使用单调栈优化。

[image](https://www.google.com/s2/favicons?domain=https://atcoder.jp\&sz=32)

AtCoder Beginner Contest 213



## 你现在最值得练习哪几道？

如果是为了提高 ICPC 比赛中识别并使用模板的能力，我建议按这个顺序：

推荐练习路线

按优先级排序

1\. CSES Repeating Substring

SA 基础 · 先确保会用 LCP

2\. 洛谷 P3804

SAM 基础 · 掌握 occ 与 len

3\. CSES Substring Order I

SA 变形 · 巩固你刚学会的新增子串公式

4\. AtCoder ABC141 E

SA 变形 · 学习处理不重叠限制

5\. CSES Substring Distribution

区间贡献 · 建立状态长度区间的直觉

6\. CF 271D Good Substrings

SAM 变形 · 学习 SAM 与双指针的结合

已完成 0/6 道

重置

尤其推荐第 7 题 CSES Substring Order I。 你刚刚花了不少时间理解：

\\[ n-sa[i]-lcp[i] \\]

这道题恰好能让你真正理解，这个数量不仅能用来统计不同子串总数，还能帮助你按照字典序定位具体子串。

如果只想挑一道最贴近刚才讲解、又不只是套模板的题，就先做它。
