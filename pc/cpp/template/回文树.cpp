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
