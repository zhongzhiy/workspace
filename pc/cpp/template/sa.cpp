#include <bits/stdc++.h>
using namespace std;

struct SuffixArray {
    string s;
    vector<int> sa, rk, lcp;

    explicit SuffixArray(const string& str) : s(str) {
        int n = (int)s.size();
        if (!n) return;

        sa.resize(n);
        rk.resize(n);
        lcp.assign(n, 0);

        vector<int> tmp(n), nr(n);
        iota(sa.begin(), sa.end(), 0);

        for (int i = 0; i < n; ++i)
            rk[i] = (unsigned char)s[i] + 1;

        int M = max(258, n + 2);
        vector<int> cnt(M);

        // 倍增构造 SA，使用基数排序
        for (int k = 1; k < n; k *= 2) {
            fill(cnt.begin(), cnt.end(), 0);

            // 按第二关键字排序
            for (int p : sa)
                ++cnt[p + k < n ? rk[p + k] : 0];

            for (int i = 1; i < M; ++i)
                cnt[i] += cnt[i - 1];

            for (int i = n - 1; i >= 0; --i) {
                int p = sa[i];
                int key = p + k < n ? rk[p + k] : 0;
                tmp[--cnt[key]] = p;
            }

            // 按第一关键字排序
            fill(cnt.begin(), cnt.end(), 0);

            for (int p : tmp)
                ++cnt[rk[p]];

            for (int i = 1; i < M; ++i)
                cnt[i] += cnt[i - 1];

            for (int i = n - 1; i >= 0; --i) {
                int p = tmp[i];
                sa[--cnt[rk[p]]] = p;
            }

            // 更新排名
            int classes = 1;
            nr[sa[0]] = classes;

            for (int i = 1; i < n; ++i) {
                int x = sa[i - 1], y = sa[i];

                pair<int, int> a = {
                    rk[x], x + k < n ? rk[x + k] : 0
                };
                pair<int, int> b = {
                    rk[y], y + k < n ? rk[y + k] : 0
                };

                if (a != b) ++classes;
                nr[y] = classes;
            }

            rk.swap(nr);
            if (classes == n) break;
        }

        // 构造最终的 rk
        for (int i = 0; i < n; ++i)
            rk[sa[i]] = i;

        // Kasai 算法：O(n) 构造 LCP
        int h = 0;

        for (int i = 0; i < n; ++i) {
            int r = rk[i];

            if (r == 0) {
                h = 0;
                continue;
            }

            int j = sa[r - 1];

            while (i + h < n && j + h < n &&
                   s[i + h] == s[j + h])
                ++h;

            lcp[r] = h;

            if (h) --h;
        }
    }

    // 不同非空子串数量
    long long distinct() const {
        long long n = s.size();
        long long ans = n * (n + 1) / 2;

        for (int x : lcp) ans -= x;
        return ans;
    }

    // 最长重复子串长度
    int longestRepeated() const {
        if (lcp.empty()) return 0;
        return *max_element(lcp.begin(), lcp.end());
    }

    // 模式串 p 出现次数（p 非空）
    int occurrence(const string& p) const {
        int n = sa.size();

        auto bound = [&](bool upper) {
            int lo = 0, hi = n;

            while (lo < hi) {
                int mid = (lo + hi) / 2;
                int cmp = s.compare(sa[mid], p.size(), p);

                if (cmp < 0 || (upper && cmp == 0))
                    lo = mid + 1;
                else
                    hi = mid;
            }
            return lo;
        };

        return bound(true) - bound(false);
    }
};
