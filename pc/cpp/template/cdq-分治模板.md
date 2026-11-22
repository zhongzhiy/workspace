
1. 三维偏序统计型 CDQ：归并排序 + 树状数组。
2. 偏序 DP 型 CDQ：左递归 → 左半贡献右半 → 右递归。

这两种模板最重要的区别是递归顺序。

# 一、三维偏序 CDQ 模板

给定 n 个三维点 $(x_i,y_i,z_i)$，求每个点被多少个点支配：


$ x_j\le x_i,\quad y_j\le y_i,\quad z_j\le z_i $

通常也称为三维偏序计数。

下面采用经典做法：

- 第一维 `x`：排序。
- 第二维 `y`：CDQ + 归并。
- 第三维 `z`：树状数组。
- 相同三维点：先去重、记录出现次数。

时间复杂度：

$ \boxed{O(n\log^2 n)} $

```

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

这是经典 P3810 格式：输入 `n k`，并假设 $1\le z_i\le k$。如果题目没有这个范围，需要先对 z 坐标离散化。最终输出的是每个支配数量对应的点数，而不是逐点答案。

## 这个模板最值得记住的部分

```
cdq(l, mid);
cdq(mid + 1, r);

// 左半对右半的贡献
calc(l, mid, r);

// 按第二维归并
merge(l, mid, r);
```

因为计数贡献是独立的，不存在状态转移依赖，所以可以先递归左右两部分。

# 二、偏序 DP 型 CDQ 模板

这一种就是你刚刚那道红色区间最大总长度题所使用的 CDQ。

考虑这样一类 DP：

$ \boxed{ dp[i]=\max\left( dp[i-1], g(i)+ \max\_{\substack{j\<i\\\x_j\le x_i\\\y_j\le y_i}} \left(dp[j]+h(j)\right) \right) } $

其中 $g(i)$ 只依赖当前状态，$h(j)$ 只依赖转移来源。

对于你的红色区间原题：

$ g(i)=i,\qquad h(j)=-j $

因此：

$ dp[i]=\max\left( dp[i-1], i+\max\_{\substack{j\<i\\\S_j\le S_i\\\T_j\le T_i}} (dp[j]-j) \right) $

### 可直接使用的代码

下面沿用之前的预排序 + 稳定划分写法，避免在 CDQ 内部重复排序。

```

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

$ \boxed{O(n\log^2 n)\text{ 时间},\quad O(n)\text{ 空间}} $

# 三、两种 CDQ 的核心区别

|              | 偏序统计型             | 偏序 DP 型           |
| ------------ | ----------------- | ----------------- |
| 典型问题         | 三维偏序计数            | 红色区间 DP           |
| 左半是否需要先算出 DP | 不需要               | 需要                |
| 递归顺序         | 左 → 右 → 贡献        | 左 → 贡献 → 右        |
| 树状数组维护       | `sum / count`     | `max(dp[j]+h(j))` |
| 当前层结束后       | 归并有序数组            | 保持稳定划分            |
| 常见复杂度        | $O(n\log^2n)$ | $O(n\log^2n)$ |

## 四、赛场极简记忆模板

如果只能记住两段代码，记住这两个。

1\. 普通三维偏序

```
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

2\. DP 优化

```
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

$ \boxed{ \begin{aligned} &\text{点对贡献彼此独立} &&\Rightarrow \text{统计型 CDQ}\\\ &\text{后面的状态依赖前面的 DP} &&\Rightarrow \text{DP 型 CDQ} \end{aligned} } $

对于你现在的 ICPC 训练，我建议先把第一份 P3810 三维偏序模板记熟，再把第二份红色区间题当作 DP-CDQ 的代表题。 这两道题分别覆盖 CDQ 最常用的两种思维模式。