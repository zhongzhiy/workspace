#import "@preview/codly:2.0.0" as codly
#import "@preview/cmarker:0.1.10"
#set page(columns: 2, margin: 13pt)
#set text(font: ("Times New Roman", "Noto Sans CJK SC"), size: 12pt, lang: "zh", region: "cn")
#let font-code = ("JetBrainsMono NF")
#show raw:set text(font:font-code, size: 7.5pt)
#show raw.where(block: true): codly.new
#set page(numbering: "1/1", number-align: right)
#set heading(numbering: "1.1")

#outline(title: [目录])
#pagebreak()

= 调试代码
== 编译期查错
```sh
g++ -std=gnu++17 -O2 -g \
    -Wall -Wextra -Wshadow -Wconversion \
    main.cpp -o main
```
== 运行期查错
```sh
g++ -std=gnu++17 -O0 -g \
    -fsanitize=address,undefined \
    -D_GLIBCXX_DEBUG \
    -fno-omit-frame-pointer \
    main.cpp -o debug
```

== 断言
```cpp
assert(l <= r);
```

= 回文自动机模板
```cpp
#include <iostream>
#include <string>
#include <vector>
#include <cstring>

using namespace std;

constexpr int N = 5e5 + 10;

struct Node {
  int len;
  int fail;
  int son[26];
  int sz; // 以当前节点为结尾的回文后缀个数（即 fail 树深度）

  void init(int _len) {
    memset(son, 0, sizeof(son));
    fail = sz = 0;
    len = _len;
  }
} tr[N];

int s[N];
int last = 0;
int R = 0;
int num = 1;

void init() {
  last = 0;
  tr[0].init(0);
  tr[1].init(-1);
  tr[0].fail = 1;
  tr[1].fail = 0;
  num = 1;
  R = 0;
  s[0] = -1; // 仅需设置哨兵，无需 memset 整个 s 数组
}

int getfail(int p) {
  while (s[R - tr[p].len - 1] != s[R]) {
    p = tr[p].fail;
  }
  return p;
}

void insert(int x) {
  s[++R] = x;
  int fa = getfail(last);

  // 如果还没有对应的回文串节点，新建节点
  if (!tr[fa].son[x]) {
    int now = ++num;
    tr[now].init(tr[fa].len + 2);

    // 显式特判：若父节点是奇根(1)，则单字符回文串的 fail 指向偶根(0)
    tr[now].fail = (fa == 1) ? 0 : tr[getfail(tr[fa].fail)].son[x];
    tr[now].sz = tr[tr[now].fail].sz + 1;
    tr[fa].son[x] = now;
  }

  last = tr[fa].son[x];
}

void solve() {
  init();
  string str; cin >> str;

  int n = str.size();
  for (int i = 0; i < n; ++i) {
    int c = (str[i] - 'a' );
    insert(c);
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  solve();

  return 0;
}

```

= KMP
```cpp
const int N = 1e3 + 10;
vector<int> pref(string& s) {
  int n = s.size();
  vector<int> pi(n);

  for(int i = 1; i < n; ++i) {
    int j = pi[i-1];

    while(j > 0 && s[i] != s[j])
      j = pi[j-1];

    if(s[i] == s[j]) j++;

    pi[i] = j;
  }
  return pi;
}

int cnt = 0;
void find(string &text, string &pattern) {
  vector<int> pi = pref(pattern);
  int n = text.size(), m = pattern.size();
  int j = 0;

  for(int i = 0;i < n; i++) {
    while(j>0 && text[i] != pattern[j])
      j = pi[j-1];

    if(text[i] == pattern[j]) j++;

    if(j == m) {
      cnt++;
      j = pi[j-1];
    }
  }
}

signed main() {
  string text, pattern;
  cin >> text >> pattern;
  find(text, pattern);
  cout << cnt << endl;

}
```

= 对拍程序
== check 程序
```bash
#!/bin/bash
# 用chmod +x check.sh给脚本添加执行权限
g++ gen.cpp -o gen -O2
g++ toc.cpp -o my -O2
g++ main.cpp -o bf -O2

for ((i=1;;i++)); do
  ./gen > in.txt
  ./my < in.txt > my.out
  ./bf < in.txt > bf.out
  if ! diff -ZB my.out bf.out > /dev/null; then
    echo -e "\n❌ WA on Test $i"
    exit 0
  fi
  printf "\r✅ Passed %d" "$i"
  done
  ```

  ```cpp
  // cpp 版本
  #include <iostream>
  #include <cstdlib>

  int main() {
    // 编译三份代码
    if (system("g++ gen.cpp -o gen -O2 && g++ toc.cpp -o my -O2 && g++ main.cpp -o bf -O2")) return 1;

    for (int i = 1; ; ++i) {
      // 任何一步非 0 返回（崩溃 / 异常退出）都会中断执行
      if (system("./gen > in.txt && ./my < in.txt > my.out && ./bf < in.txt > bf.out")) {
        std::cout << "\n❌ RE on Test " << i << std::endl;
        return 0;
      }
      // 对比输出
      if (system("diff -ZB my.out bf.out > /dev/null")) {
        std::cout << "\n❌ WA on Test " << i << std::endl;
        return 0;
      }
      std::cout << "\r✅ Passed " << i << std::flush;
    }
  }
  ```
  == 随机数据生成器
  ```cpp
  #include <iostream>
  #include <vector>
  #include <random>
  #include <chrono>
  #include <algorithm>
  #include <numeric>

  using namespace std;

  // 1. 改用 64 位梅森旋转算法
  mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

  // 生成 [l, r] 范围内的随机整数 (支持 64 位)
  long long rnd(long long l, long long r) {
    if (l > r) swap(l, r);
    return uniform_int_distribution<long long>(l, r)(rng);
  }

  // 生成随机数组
  vector<long long> gen_array(int n, long long min_val, long long max_val) {
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
      a[i] = rnd(min_val, max_val);
    }
    return a;
  }

  // 生成树：type = 0 随机树，type = 1 链 (卡深度/爆栈)，type = 2 菊花图 (卡度数)
  void print_tree(int n, int type = 0) {
    vector<pair<int, int>> edges;
    edges.reserve(n - 1);

    // 随机打乱节点编号映射，彻底打破 "1 一定是根" 或 "父节点编号 < 子节点" 的假象
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    shuffle(p.begin() + 1, p.end(), rng);

    if (type == 1) {
      // 链 (Line / Chain)
      for (int i = 2; i <= n; i++) {
        edges.emplace_back(p[i], p[i - 1]);
      }
    } else if (type == 2) {
      // 菊花图 (Star)
      for (int i = 2; i <= n; i++) {
        edges.emplace_back(p[i], p[1]);
      }
    } else {
      // 普通随机树
      for (int i = 2; i <= n; i++) {
        edges.emplace_back(p[i], p[rnd(1, i - 1)]);
      }
    }

    // 打乱边的顺序与边的方向
    for (auto &[u, v] : edges) {
      if (rnd(0, 1)) swap(u, v);
    }
    shuffle(edges.begin(), edges.end(), rng);

    for (const auto &[u, v] : edges) {
      cout << u << " " << v << "\n";
    }
  }

  // 生成合法的随机区间 [l, r]，满足 1 <= l <= r <= n
  pair<int, int> gen_range(int n) {
    int l = rnd(1, n);
    int r = rnd(1, n);
    if (l > r) swap(l, r);
    return {l, r};
  }

  int main(int argc, char* argv[]) {
    // 结合对拍传入的测试轮数混合哈希，防止快速循环时种子撞车
    if (argc > 1) {
      uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();
      seed ^= (stoull(argv[1]) * 0x9e3779b97f4a7c15ULL);
      rng.seed(seed);
    }

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // ---------------- 实际造数据区域 ----------------
    int n = rnd(1, 100);
    cout << n << "\n";

    // 比如：以 10% 概率生成链，10% 菊花图，80% 随机树
    int tree_type = 0;
    int roll = rnd(1, 10);
    if (roll == 1) tree_type = 1;
    else if (roll == 2) tree_type = 2;

    print_tree(n, tree_type);

    return 0;
  }
  ```



= 后缀自动机
== 先选算法

  - 后缀字典序、后缀排名、两个后缀 LCP、第 k 小不同子串 → SA。
  - 子串出现次数、出现 >=k 次、两串最长公共子串、在线末尾追加字符 → SAM。
  - 不同子串总数、最长重复子串 → 两者都可以。

=== SA（0-based）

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

 === SAM（只支持 'a'..'z'）

  - `next[v][c]` = 追加字符 c 的转移。
  - `len[v]` = 状态代表的最长串长度。
  - `link[v]` = 后缀链接（严格缩短长度）。
  - 状态 v 代表的子串长度：`[len[link[v]]+1, len[v]]`。
  - 总不同子串：`sum(len[v] - len[link[v]])`。
  - `occ[cur]=1`；`occ[clone]=0`；建完后按 `len` \*降序\*累加到 `link[v]`。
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

 === 四个坑

  1. 字符集：SAM 这个板子仅 `a`~`z`；SA 用任意字节串。
  2. 重复出现可重叠；题目要求不重叠时必须另外检查出现位置。
  3. SAM 先构建、后 `buildOccurrence()`，不能反过来；本板子不支持之后继续 `extend()`。
  4. 所有下标从 0 开始；`kth(k)` 的 k 从 1 开始。

  ```cpp
  #include<bits/stdc++.h>
  using namespace std;


  struct SAM {
      struct State {
          array<int, 26> next;
          int link = -1;
          int len = 0;
          long long occ = 0;

          State() {
              next.fill(-1);
          }
      };

      vector<State> st;
      int last = 0;

      explicit SAM(int n = 0) {
          st.reserve(2 * n + 1);
          st.emplace_back();  // 0 是根节点
      }

      void extend(char ch) {
          int c = ch - 'a';

          int cur = (int)st.size();
          st.emplace_back();

          st[cur].len = st[last].len + 1;
          st[cur].occ = 1;

          int p = last;

          // 补上缺少的转移
          while (p != -1 && st[p].next[c] == -1) {
              st[p].next[c] = cur;
              p = st[p].link;
          }

          if (p == -1) {
              st[cur].link = 0;
          } else {
              int q = st[p].next[c];

              if (st[p].len + 1 == st[q].len) {
                  st[cur].link = q;
              } else {
                  // 创建 clone 状态
                  int clone = (int)st.size();
                  st.push_back(st[q]);

                  st[clone].len = st[p].len + 1;
                  st[clone].occ = 0;

                  while (p != -1 && st[p].next[c] == q) {
                      st[p].next[c] = clone;
                      p = st[p].link;
                  }

                  st[q].link = clone;
                  st[cur].link = clone;
              }
          }

          last = cur;
      }

      explicit SAM(const string& s) : SAM((int)s.size()) {
          for (char c : s) extend(c);
      }

      // 不同非空子串数量
      long long distinct() const {
          long long ans = 0;

          for (int v = 1; v < (int)st.size(); ++v) {
              ans += st[v].len - st[st[v].link].len;
          }
          return ans;
      }

      // 统计所有状态的出现次数
      // 注意：建完 SAM 后调用一次，不要重复调用
      void buildOccurrence() {
          int mx = 0;

          for (auto &v : st)
              mx = max(mx, v.len);

          vector<int> cnt(mx + 1);
          vector<int> order(st.size());

          // 按 len 计数排序
          for (auto &v : st)
              ++cnt[v.len];

          for (int i = 1; i <= mx; ++i)
              cnt[i] += cnt[i - 1];

          for (int i = 0; i < (int)st.size(); ++i)
              order[--cnt[st[i].len]] = i;

          // 从长到短累加 occ
          for (int i = (int)order.size() - 1; i > 0; --i) {
              int v = order[i];
              st[st[v].link].occ += st[v].occ;
          }
      }

      // 非空子串 p 的出现次数
      // 必须先调用 buildOccurrence()
      long long count(const string& p) const {
          int v = 0;

          for (char ch : p) {
              int c = ch - 'a';

              if (st[v].next[c] == -1)
                  return 0;

              v = st[v].next[c];
          }

          return st[v].occ;
      }

      // 与字符串 t 的最长公共子串长度
      int longestCommonSubstring(const string& t) const {
          int v = 0;
          int len = 0;
          int best = 0;

          for (char ch : t) {
              int c = ch - 'a';

              while (v != 0 && st[v].next[c] == -1) {
                  v = st[v].link;
                  len = st[v].len;
              }

              if (st[v].next[c] != -1) {
                  v = st[v].next[c];
                  ++len;
              } else {
                  v = 0;
                  len = 0;
              }

              best = max(best, len);
          }

          return best;
      }

      // 至少出现 k 次的最长子串长度
      // 必须先调用 buildOccurrence()
      int longestAtLeast(int k) const {
          int ans = 0;

          for (auto &v : st) {
              if (v.occ >= k)
                  ans = max(ans, v.len);
          }
          return ans;
      }
  };

  ```

= CDQ 分治模板

  1. 三维偏序统计型 CDQ：归并排序 + 树状数组。
  2. 偏序 DP 型 CDQ：左递归 → 左半贡献右半 → 右递归。

  这两种模板最重要的区别是递归顺序。

== 一、三维偏序 CDQ 模板

  给定 n 个三维点 $ (x_i,y_i,z_i) $，求每个点被多少个点支配：


  $ x_j lt.eq x_i,y_j lt.eq y_i,quad z_j lt.eq z_i $

  通常也称为三维偏序计数。

  下面采用经典做法：

  - 第一维 `x`：排序。
  - 第二维 `y`：CDQ + 归并。
  - 第三维 `z`：树状数组。
  - 相同三维点：先去重、记录出现次数。

  时间复杂度：

  $O(n log^2 n) $

  ```cpp

  #include <bits/stdc++.h>
  using namespace std;

  struct Node {
      int x, y, z;
      int cnt = 1;    // 完全相同的点的数量
      int ans = 0;    // 被支配的其他点数量
  };

  struct Fenwick {
      int n;
      vector<int> tr;

      Fenwick(int n) : n(n), tr(n + 1, 0) {}

      void add(int x, int v) {
          for (; x <= n; x += x & -x)
              tr[x] += v;
      }

      int query(int x) {
          int res = 0;
          for (; x > 0; x -= x & -x)
              res += tr[x];
          return res;
      }
  };

  vector<Node> a, tmp;
  unique_ptr<Fenwick> bit;

  // a[l..r] 在返回时按 y 升序排列
  void cdq(int l, int r) {
      if (l >= r) return;

      int mid = (l + r) / 2;

      cdq(l, mid);
      cdq(mid + 1, r);

      // 左半贡献到右半
      int i = l;

      for (int j = mid + 1; j <= r; ++j) {
          while (i <= mid && a[i].y <= a[j].y) {
              bit->add(a[i].z, a[i].cnt);
              ++i;
          }

          a[j].ans += bit->query(a[j].z);
      }

      // 清空当前层添加的点
      for (int k = l; k < i; ++k)
          bit->add(a[k].z, -a[k].cnt);

      // 按 y 归并
      i = l;
      int j = mid + 1, k = l;

      while (i <= mid && j <= r) {
          if (a[i].y <= a[j].y)
              tmp[k++] = a[i++];
          else
              tmp[k++] = a[j++];
      }

      while (i <= mid) tmp[k++] = a[i++];
      while (j <= r) tmp[k++] = a[j++];

      for (int p = l; p <= r; ++p)
          a[p] = tmp[p];
  }

  void solve() {
      int n, k;
      cin >> n >> k; // k 是 z 的最大值

      vector<Node> raw(n);

      for (auto &p : raw)
          cin >> p.x >> p.y >> p.z;

      sort(raw.begin(), raw.end(),
           [](const Node &a, const Node &b) {
               return tie(a.x, a.y, a.z)
                    < tie(b.x, b.y, b.z);
           });

      // 合并完全相同的点
      a.clear();

      for (auto p : raw) {
          if (!a.empty() &&
              tie(a.back().x, a.back().y, a.back().z)
              == tie(p.x, p.y, p.z)) {
              a.back().cnt++;
          } else {
              a.push_back(p);
          }
      }

      int m = a.size();
      tmp.resize(m);
      bit = make_unique<Fenwick>(k);

      cdq(0, m - 1);

      // freq[t] = 恰好被 t 个其他点支配的点数
      vector<int> freq(n, 0);

      for (auto &p : a) {
          int t = p.ans + p.cnt - 1;
          freq[t] += p.cnt;
      }

      for (int x : freq)
          cout << x << '\n';
  }

  int main() {
      ios::sync_with_stdio(false);
      cin.tie(nullptr);

      solve();
  }

  ```

  这是经典 P3810 格式：输入 `n k`，并假设 $1 lt.eq z_i lt.eq k$。如果题目没有这个范围，需要先对 z 坐标离散化。最终输出的是每个支配数量对应的点数，而不是逐点答案。

===  这个模板最值得记住的部分

  ```cpp
  cdq(l, mid);
  cdq(mid + 1, r);

  // 左半对右半的贡献
  calc(l, mid, r);

  // 按第二维归并
  merge(l, mid, r);
  ```

  因为计数贡献是独立的，不存在状态转移依赖，所以可以先递归左右两部分。

  == 二、偏序 DP 型 CDQ 模板

  这一种就是你刚刚那道红色区间最大总长度题所使用的 CDQ。

  考虑这样一类 DP：

  $  "dp[i]" = max ( "dp[i-1]", g(i)+ max_{{j<i,x_j lt.eq x_i, y_j lt.eq y_i}} ("dp[j]+h(j)")) $

  其中 $g(i)$ 只依赖当前状态，$h(j)$ 只依赖转移来源。

  对于你的红色区间原题：

  $ g(i)=i,\qquad h(j)=-j $

  因此：

  $ "dp[i]"=max( "dp[i-1]", i+max_{{j<i,S_j lt.eq S_i,T_j lt.eq T_i}} ("dp[j]-j") ) $

  ===  可直接使用的代码

  下面沿用之前的预排序 + 稳定划分写法，避免在 CDQ 内部重复排序。

  ```cpp

  #include <bits/stdc++.h>
  using namespace std;

  const int NEG = -1e9;

  struct Fenwick {
      int n, tim = 0;
      vector<int> tr, tag;

      Fenwick(int n) : n(n),
          tr(n + 1, NEG), tag(n + 1, 0) {}

      void clear() { ++tim; }

      void update(int x, int v) {
          for (; x <= n; x += x & -x) {
              if (tag[x] != tim) {
                  tag[x] = tim;
                  tr[x] = NEG;
              }
              tr[x] = max(tr[x], v);
          }
      }

      int query(int x) {
          int res = NEG;
          for (; x > 0; x -= x & -x) {
              if (tag[x] == tim)
                  res = max(res, tr[x]);
          }
          return res;
      }
  };

  void solve() {
      int n;
      cin >> n;

      vector<int> x(n + 1), y(n + 1);
      vector<int> dp(n + 1);
      vector<int> ord(n + 1), tmp(n + 1);

      // 红色区间题：二维前缀和
      for (int i = 1; i <= n; ++i) {
          int r, yellow, b;
          cin >> r >> yellow >> b;
          x[i] = x[i-1] + r - yellow;
          y[i] = y[i-1] + r - b;
      }

      // 对所有前缀点按 x 排序
      iota(ord.begin(), ord.end(), 0);

      sort(ord.begin(), ord.end(), [&](int a, int b) {
          if (x[a] != x[b]) return x[a] < x[b];
          return a < b;
      });

      int shift = n + 2;
      Fenwick bit(2 * n + 5);

      auto cdq = [&](auto&& self, int l, int r) -> void {
          if (l == r) {
              if (l > 0)
                  dp[l] = max(dp[l], dp[l-1]);
              return;
          }

          int mid = (l + r) / 2;

          // 稳定划分，左右仍然按 x 有序
          int p1 = l, p2 = mid + 1;

          for (int k = l; k <= r; ++k) {
              int id = ord[k];

              if (id <= mid)
                  tmp[p1++] = id;
              else
                  tmp[p2++] = id;
          }

          for (int k = l; k <= r; ++k)
              ord[k] = tmp[k];

          // 左半 DP
          self(self, l, mid);

          // 左半 -> 右半
          bit.clear();
          int p = l;

          for (int q = mid + 1; q <= r; ++q) {
              int j = ord[q];

              while (p <= mid && x[ord[p]] <= x[j]) {
                  int i = ord[p++];
                  bit.update(y[i] + shift, dp[i] - i);
              }

              int best = bit.query(y[j] + shift);

              if (best != NEG)
                  dp[j] = max(dp[j], j + best);
          }

          // 右半 DP
          self(self, mid + 1, r);
      };

      cdq(cdq, 0, n);

      cout << dp[n] << '\n';
  }

  int main() {
      ios::sync_with_stdio(false);
      cin.tie(nullptr);

      solve();
  }

  ```

  复杂度：

  $ O(n log^2 n) { "时间"},quad O(n)  "空间"} $

  ==  三、两种 CDQ 的核心区别

  |              | 偏序统计型             | 偏序 DP 型           |
  | ------------ | ----------------- | ----------------- |
  | 典型问题         | 三维偏序计数            | 红色区间 DP           |
  | 左半是否需要先算出 DP | 不需要               | 需要                |
  | 递归顺序         | 左 → 右 → 贡献        | 左 → 贡献 → 右        |
  | 树状数组维护       | `sum / count`     | `max(dp[j]+h(j))` |
  | 当前层结束后       | 归并有序数组            | 保持稳定划分            |
  | 常见复杂度        | $O(n log^2n)$ | $O(n log^2n)$ |

  === 四、赛场极简记忆模板

  如果只能记住两段代码，记住这两个。

  1. 普通三维偏序

  ```cpp
  void cdq(int l, int r) {
      if (l >= r) return;

      int mid = (l + r) / 2;

      cdq(l, mid);
      cdq(mid + 1, r);

      // 计算左半对右半的贡献
      // 左右已经按第二维有序
      // 用树状数组处理第三维

      // 清理树状数组

      // 将左右按第二维归并
  }
  ```

  2. DP 优化

  ```cpp
  void cdq(int l, int r) {
      if (l >= r) {
          // 完成当前 DP 状态的基础转移
          return;
      }

      int mid = (l + r) / 2;

      // 如有需要，先稳定划分或准备好有序序列

      cdq(l, mid);

      // 利用已经计算好的左半 DP
      // 更新右半 DP

      cdq(mid + 1, r);
  }
  ```

  最后记住这个判断：
  $"点对贡献彼此独立" => "统计型 CDQ" \
  "后面的状态依赖前面的 DP" => "DP 型 CDQ"$

  对于你现在的 ICPC 训练，我建议先把第一份 P3810 三维偏序模板记熟，再把第二份红色区间题当作 DP-CDQ 的代表题。 这两道题分别覆盖 CDQ 最常用的两种思维模式。

= SOS DP
```cpp

using ll = long long;

// 子集 / 超集 SOS
// inverse = false: zeta transform
// inverse = true : Mobius inversion
void SOS(vector<ll>& f, int n,
         bool superset = false,
         bool inverse = false) {
    int N = 1 << n;

    for (int i = 0; i < n; ++i) {
        for (int s = 0; s < N; ++s) {
            int bit = 1 << i;

            if (!superset) {
                // 所有子集
                if (s & bit) {
                    if (!inverse)
                        f[s] += f[s ^ bit];
                    else
                        f[s] -= f[s ^ bit];
                }
            } else {
                // 所有超集
                if (!(s & bit)) {
                    if (!inverse)
                        f[s] += f[s | bit];
                    else
                        f[s] -= f[s | bit];
                }
            }
        }
    }
}

```

= 笛卡尔树

给定一个 $[1 , n]$ 的排列 $p$，构建其笛卡尔树。

即构建一棵二叉树，满足：

1. 每个节点的编号满足二叉搜索树的性质。
2. 节点 $i$ 的权值为 $p_i$，每个节点的权值满足小根堆的性质。

---

在笛卡尔树中, 下标满足二叉搜索树的性质, 权值满足小根堆的性质,

那么在增添节点的过程中, 当前增添的节点总是在二叉树的最右侧


每个点也只有一个连续的时间段存在于右链上,

用栈维护这个右链, 当新节点的权值小于栈顶节点的权值时, 栈顶节点出栈, 直到栈顶节点的权值小于新节点的权值,
```cpp
int n;
int p[N], sta[N], rt[N], lt[N];

void build(){
    int top =0,  cur = 0; //栈顶, 总是最近加入的节点
    for(int i = 1;i <= n; ++i){
        cur = top;
        while(cur && p[sta[cur]] > p[i]) cur--;  //在栈中(也就是在右链上)找到第一个小于当前节点的节点, 这个节点就是当前节点的父亲
        if(cur) rt[sta[cur]] = i;  //如果栈中有小于当前节点的节点, 那么这个节点就是当前节点的父亲, 当前节点是这个节点的右儿子

        if(cur < top) lt[i] = sta[cur+1];  //如果栈中有大于当前节点的节点, 那么这些节点都是当前节点的左儿子, 其中最靠近当前节点的那个节点就是当前节点的左儿子
        sta[++cur] = i;  //当前节点入栈, 也就是加入右链
        top = cur; //更新栈顶
    }
}

void solve(){
    cin >> n;
    fi(n) cin >> p[i];
    build();

    int l = 0, r= 0;
    fi(n){
        l ^= i * (lt[i] + 1);
        r ^= i * (rt[i] + 1);
    }
    cout << l << ' ' << r << endl;
}
```

= FHQ treap
实现区间翻转和区间求和查询

```cpp
#include <iostream>
#include <random>
#define int long long
using namespace std;

// 引入高强度随机数生成器
mt19937 rng(114514);

constexpr int N = 2e5 + 10;

struct FHQ_Treap {
    int l[N], r[N], val[N], priority[N], sz[N], sum[N], lazy[N];
    int root, node_cnt;

    // 清空 / 初始化
    void init() {
        root = node_cnt = 0;
    }

    // 向上更新子树大小
    void push_up(int u) {
        sz[u] = sz[l[u]] + sz[r[u]] + 1;
        sum[u] = sum[l[u]] + sum[r[u]] + val[u];
    }

    void push_down(int u){
        if(!lazy[u] || !u) return;
        swap(l[u], r[u]);
        if(l[u]) lazy[l[u]] ^= 1;
        if(r[u]) lazy[r[u]] ^= 1;
        lazy[u] = 0;
    }

    // 新建一个节点
    int create_node(int v) {
        node_cnt++;
        l[node_cnt] = r[node_cnt] = 0;
        val[node_cnt] = v;
        priority[node_cnt] = rng(); // 赋予随机优先级
        sz[node_cnt] = 1;
        sum[node_cnt] = v;
        return node_cnt;
    }

    void split(int u, int v, int &x, int &y) {
        if (!u) {
            x = y = 0;
            return;
        }
        push_down(u);
        int left_size = sz[l[u]];
        if (left_size + 1 <= v) {
            x = u; // 当前节点属于左树
            split(r[u], v - left_size - 1, r[u], y); // 递归去分裂它的右子树
            push_up(x);
        } else {
            y = u; // 当前节点属于右树
            split(l[u], v, x, l[u]); // 递归去分裂它的左子树
            push_up(y);
        }
    }

    // 核心操作：合并树 x 和树 y, x 放在 y的左边
    int merge(int x, int y) {
        if (!x || !y) return x + y;

        // 依据随机优先级，决定谁做父亲（这里以小根堆为例）
        if (priority[x] < priority[y]) {
            push_down(x);
            r[x] = merge(r[x], y); // x 做父亲，y 去和 x 的右子树合并
            push_up(x);
            return x;
        } else {
            push_down(y);
            l[y] = merge(x, l[y]); // y 做父亲，x 去和 y 的左子树合并
            push_up(y);
            return y;
        }
    }

    // 高级外挂：插入一个值 v
    void insert(int v) {
        root = merge(root, create_node(v));
    }

    void rev(int l, int r){
        int x, y, z;
        split(root, r, x, z);
        split(x, l-1, x, y);
        lazy[y] ^= 1;
        root = merge(merge(x, y), z);
    }

    int get_sum(int l, int r){
        int x, y, z;
        split(root, r, x, z);
        split(x, l-1, x, y);
        int res = sum[y];
        root = merge(merge(x, y), z);
        return res;
    }

} treap;


signed main(){
    ios::sync_with_stdio(0);cin.tie(0); cout.tie(0);
    int n, m; cin >> n >> m;
    treap.init();
    for(int i= 1; i <= n; ++i){
        int x; cin >> x;
        treap.insert(x);
    }
    for(int i= 1;i <= m; ++i){
        int op, l, r; cin >> op >> l >> r;
        if(op == 1) treap.rev(l, r);
        else cout << treap.get_sum(l, r) << endl;
    }
}

```

= 补充知识
1. 欧拉定理: $V - E + F_{"内部"} = 1$
2. 开根号
```cpp
int g = sqrt(n);
while((g + 1) <= n / (g + 1)) g++;
while( g > n / g) g--;
return g
```

3.
