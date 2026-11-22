# SA + SAM 考前一分钟速记（C++17）

## 先选算法

- **后缀字典序、后缀排名、两个后缀 LCP、第 k 小不同子串** → SA。
- **子串出现次数、出现 >=k 次、两串最长公共子串、在线末尾追加字符** → SAM。
- **不同子串总数、最长重复子串** → 两者都可以。

## SA（0-based）

- `sa[r]` = 字典序排名 r 的后缀起点。
- `rk[i]` = 后缀 `s[i...]` 的字典序排名。
- `lcp[r]` = `LCP(s[sa[r-1]...], s[sa[r]...])`；`lcp[0]=0`。
- 第 r 个后缀新增子串：`n-sa[r]-lcp[r]`。
- 总不同子串：`n*(n+1)/2 - sum(lcp)`，使用 `long long`。
- 最长重复子串：`max(lcp)`。
- 至少出现 k 次的最长串：长度 `k-1` 的 LCP 窗口最小值，再取最大（单调队列）。
- 第 k 小不同子串：各后缀贡献数求前缀和，二分所属后缀，在该后缀新增的长度范围内定位。
- 任意两后缀 LCP：对 `[min(rk[i],rk[j])+1, max(rk[i],rk[j])]` 上的 lcp 求最小值（RMQ）。

调用：
```cpp
SuffixArray sa(s);
sa.distinct();                 // 不同非空子串数
sa.longestRepeated();          // {位置, 长度}；不存在 {-1,0}
sa.count(p);                   // p 出现次数（允许重叠）
sa.kth(k);                     // 1-based k，返回 optional<string>
sa.longestAtLeast(k);          // 至少出现 k 次最长长度
sa.buildRMQ();
sa.lcpSuffix(i, j);            // 必须先 buildRMQ()
```

## SAM（只支持 'a'..'z'）

- `next[v][c]` = 追加字符 c 的转移。
- `len[v]` = 状态代表的最长串长度。
- `link[v]` = 后缀链接（严格缩短长度）。
- 状态 v 代表的子串长度：`[len[link[v]]+1, len[v]]`。
- 总不同子串：`sum(len[v] - len[link[v]])`。
- `occ[cur]=1`；`occ[clone]=0`；建完后按 `len` **降序**累加到 `link[v]`。
- 出现 >=k 次的最长串：`max(len[v])`，其中 `occ[v]>=k`。
- 计数乘积最大化：`max(len[v]*occ[v])`，通常要求 `occ[v]>=2`。
- 在线 `extend(c)`：新增不同子串数=`len[cur]-len[link[cur]]`。
- 每个长度的不同子串数：对状态的长度区间做差分区间加 1。

调用：
```cpp
SuffixAutomaton sam(s);
sam.distinct();                      // 不同非空子串数
sam.longestCommonSubstring(t);       // 两串最长公共子串
sam.kth(k);                          // 1-based k，返回 optional<string>
sam.distinctByLength()[L];           // 长度为 L 的不同子串数
sam.buildOccurrence();               // 所有 extend() 结束后调用
sam.count(p);                        // 非空 p 出现次数
sam.longestAtLeast(k);               // 至少出现 k 次最长长度
sam.maxLenTimesOcc();                // occ>=2 的最大长度*次数
```

## 四个坑

1. **字符集**：SAM 这个板子仅 `a`~`z`；SA 用任意字节串。
2. **重复出现可重叠**；题目要求不重叠时必须另外检查出现位置。
3. **SAM 先构建、后 `buildOccurrence()`，不能反过来；本板子不支持之后继续 `extend()`。**
4. **所有下标从 0 开始；`kth(k)` 的 k 从 1 开始。**
