#include<bits/stdc++.h>
using namespace std;


struct SAM {
    struct State {
        array<int, 26> next;
        int link = -1; //回退到最长真后缀
        int len = 0;
        long long occ = 0; //这个字串出现的次数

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
