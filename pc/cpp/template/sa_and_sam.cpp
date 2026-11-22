#include <bits/stdc++.h>
#include <cassert>
using namespace std;

// 0-based Suffix Array. Supports arbitrary byte strings.
// sa[r]: suffix start with lexicographic rank r
// rk[i]: lexicographic rank of s[i...]
// lcp[r]: LCP(sa[r-1], sa[r]), lcp[0] = 0
struct SuffixArray {
    string s;
    int n;
    vector<int> sa, rk, lcp;
    vector<long long> pref;   // pref[i+1]: number of distinct substrings contributed by sa[0..i]
    vector<int> lg;
    vector<vector<int>> rmq;

    explicit SuffixArray(const string& str) : s(str), n((int)str.size()) {
        sa.resize(n);
        rk.resize(n);
        lcp.assign(n, 0);
        pref.assign(n + 1, 0);
        if (n == 0) return;

        iota(sa.begin(), sa.end(), 0);
        for (int i = 0; i < n; ++i) rk[i] = (unsigned char)s[i] + 1;
        vector<int> t(n), nr(n), cnt(max(n + 2, 258));
        const int M = (int)cnt.size();

        // Prefix doubling with two-pass counting sort: O(n log n)
        for (int k = 1; k < n; k *= 2) {
            fill(cnt.begin(), cnt.end(), 0);
            for (int p : sa) ++cnt[p + k < n ? rk[p + k] : 0];
            for (int i = 1; i < M; ++i) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; --i) {
                int p = sa[i], key = p + k < n ? rk[p + k] : 0;
                t[--cnt[key]] = p;
            }
            fill(cnt.begin(), cnt.end(), 0);
            for (int p : t) ++cnt[rk[p]];
            for (int i = 1; i < M; ++i) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; --i) {
                int p = t[i];
                sa[--cnt[rk[p]]] = p;
            }
            int classes = 1;
            nr[sa[0]] = classes;
            for (int i = 1; i < n; ++i) {
                int x = sa[i - 1], y = sa[i];
                if (rk[x] != rk[y] ||
                    (x + k < n ? rk[x + k] : 0) !=
                    (y + k < n ? rk[y + k] : 0)) ++classes;
                nr[y] = classes;
            }
            rk.swap(nr);
            if (classes == n) break;
        }
        for (int i = 0; i < n; ++i) rk[sa[i]] = i;

        // Kasai LCP in O(n)
        int h = 0;
        for (int i = 0; i < n; ++i) {
            int r = rk[i];
            if (r == 0) { h = 0; continue; }
            int j = sa[r - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
            lcp[r] = h;
            if (h) --h;
        }
        for (int i = 0; i < n; ++i)
            pref[i + 1] = pref[i] + n - sa[i] - lcp[i];
    }

    long long distinct() const { return pref[n]; }

    // (start position, length) of a longest repeated substring; (-1,0) if none.
    pair<int, int> longestRepeated() const {
        pair<int, int> ans = {-1, 0};
        for (int i = 1; i < n; ++i)
            if (lcp[i] > ans.second) ans = {sa[i], lcp[i]};
        return ans;
    }

    // Number of occurrences of p, allowing overlaps.
    int count(const string& p) const {
        if (p.empty()) return n + 1;
        auto bound = [&](bool upper) {
            int lo = 0, hi = n;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                int cmp = s.compare(sa[mid], p.size(), p);
                if (cmp < 0 || (upper && cmp == 0)) lo = mid + 1;
                else hi = mid;
            }
            return lo;
        };
        return bound(true) - bound(false);
    }

    // 1-based k-th lexicographically smallest DISTINCT nonempty substring.
    optional<string> kth(long long k) const {
        if (k <= 0 || k > pref[n]) return nullopt;
        int i = (int)(lower_bound(pref.begin() + 1, pref.end(), k)
                      - pref.begin()) - 1;
        int length = lcp[i] + (int)(k - pref[i]);
        return s.substr(sa[i], length);
    }

    // Max length of a substring occurring >= k times; occurrences may overlap.
    int longestAtLeast(int k) const {
        if (k <= 1) return n;
        if (k > n) return 0;
        deque<int> q;
        int ans = 0, width = k - 1;
        for (int i = 1; i < n; ++i) {
            while (!q.empty() && lcp[q.back()] >= lcp[i]) q.pop_back();
            q.push_back(i);
            while (!q.empty() && q.front() <= i - width) q.pop_front();
            if (i >= width) ans = max(ans, lcp[q.front()]);
        }
        return ans;
    }

    // Optional RMQ for repeated LCP queries; call buildRMQ() first.
    void buildRMQ() {
        if (n == 0 || !rmq.empty()) return;
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) lg[i] = lg[i / 2] + 1;
        rmq.push_back(lcp);
        for (int k = 1; (1 << k) <= n; ++k) {
            int w = 1 << k;
            vector<int> row(n - w + 1);
            for (int i = 0; i + w <= n; ++i)
                row[i] = min(rmq[k - 1][i], rmq[k - 1][i + (w >> 1)]);
            rmq.push_back(move(row));
        }
    }
    int lcpSuffix(int i, int j) const {
        assert(0 <= i && i < n && 0 <= j && j < n);
        if (i == j) return n - i;
        assert(!rmq.empty());
        int a = rk[i], b = rk[j];
        if (a > b) swap(a, b);
        int L = a + 1, R = b, z = lg[R - L + 1];
        return min(rmq[z][L], rmq[z][R - (1 << z) + 1]);
    }
};

// Lowercase English letters 'a'..'z' only; max ~2*n states.
// Each state v represents ONE substring of every length in
// [st[st[v].link].len + 1, st[v].len].
struct SuffixAutomaton {
    struct Node {
        array<int, 26> next;
        int link = -1, len = 0;
        long long occ = 0;
        Node() { next.fill(-1); }
    };
    vector<Node> st;
    int last = 0, n = 0;
    long long onlineDistinct = 0;
    bool occReady = false;

    explicit SuffixAutomaton(int reserveN = 0) {
        st.reserve(2 * reserveN + 1);
        st.emplace_back(); // root = 0
    }
    explicit SuffixAutomaton(const string& s) : SuffixAutomaton((int)s.size()) {
        for (char c : s) extend(c);
    }

    void extend(char ch) {
        assert('a' <= ch && ch <= 'z' && !occReady);
        int c = ch - 'a';
        int cur = (int)st.size();
        st.emplace_back();
        st[cur].len = st[last].len + 1;
        st[cur].occ = 1;
        int p = last;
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
                int clone = (int)st.size();
                st.push_back(st[q]);
                st[clone].len = st[p].len + 1;
                st[clone].occ = 0;
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
        ++n;
        onlineDistinct += st[cur].len - st[st[cur].link].len;
    }

    long long distinct() const { return onlineDistinct; }

    // States in increasing len order, root first. O(n)
    vector<int> orderByLen() const {
        vector<int> cnt(n + 1), ord(st.size());
        for (const auto& v : st) ++cnt[v.len];
        for (int i = 1; i <= n; ++i) cnt[i] += cnt[i - 1];
        for (int i = 0; i < (int)st.size(); ++i)
            ord[--cnt[st[i].len]] = i;
        return ord;
    }

    // Call after ALL extend(). Idempotent; do not extend after calling this.
    void buildOccurrence() {
        if (occReady) return;
        auto order = orderByLen();
        for (int i = (int)order.size() - 1; i > 0; --i) {
            int v = order[i];
            st[st[v].link].occ += st[v].occ;
        }
        occReady = true;
    }

    // Number of occurrences of a nonempty pattern; requires buildOccurrence().
    long long count(const string& p) const {
        assert(occReady);
        if (p.empty()) return n + 1;
        int v = 0;
        for (char ch : p) {
            if (ch < 'a' || ch > 'z') return 0;
            int to = st[v].next[ch - 'a'];
            if (to == -1) return 0;
            v = to;
        }
        return st[v].occ;
    }

    // Longest substring appearing at least k times, overlaps allowed.
    int longestAtLeast(long long k) const {
        assert(occReady);
        int ans = 0;
        for (int v = 1; v < (int)st.size(); ++v)
            if (st[v].occ >= k) ans = max(ans, st[v].len);
        return ans;
    }

    // Maximum |p| * count(p) for strings appearing at least twice.
    long long maxLenTimesOcc() const {
        assert(occReady);
        long long ans = 0;
        for (int v = 1; v < (int)st.size(); ++v)
            if (st[v].occ >= 2)
                ans = max(ans, 1LL * st[v].len * st[v].occ);
        return ans;
    }

    // LCS of s (the SAM's source) and t: longest COMMON SUBSTRING.
    int longestCommonSubstring(const string& t) const {
        int v = 0, len = 0, ans = 0;
        for (char ch : t) {
            if (ch < 'a' || ch > 'z') { v = 0; len = 0; continue; }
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
            ans = max(ans, len);
        }
        return ans;
    }

    // ans[L]: number of distinct substrings with length exactly L, 1<=L<=n.
    vector<long long> distinctByLength() const {
        vector<long long> diff(n + 2);
        for (int v = 1; v < (int)st.size(); ++v) {
            int L = st[st[v].link].len + 1, R = st[v].len;
            ++diff[L];
            --diff[R + 1];
        }
        for (int i = 1; i <= n; ++i) diff[i] += diff[i - 1];
        diff.resize(n + 1);
        return diff;
    }

    // 1-based k-th lexicographically smallest DISTINCT nonempty substring.
    optional<string> kth(long long k) const {
        if (k <= 0 || k > distinct()) return nullopt;
        auto order = orderByLen();
        vector<long long> dp(st.size(), 0);
        for (int i = (int)order.size() - 1; i >= 0; --i) {
            int v = order[i];
            for (int c = 0; c < 26; ++c) {
                int to = st[v].next[c];
                if (to != -1) dp[v] += 1 + dp[to];
            }
        }
        int v = 0;
        string ans;
        while (k > 0) {
            bool chosen = false;
            for (int c = 0; c < 26; ++c) {
                int to = st[v].next[c];
                if (to == -1) continue;
                long long ways = 1 + dp[to];
                if (k > ways) { k -= ways; continue; }
                ans.push_back(char('a' + c));
                if (k == 1) return ans;
                --k;
                v = to;
                chosen = true;
                break;
            }
            assert(chosen);
        }
        return ans;
    }
};
