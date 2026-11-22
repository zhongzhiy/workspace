#include <functional>
#include <queue>
#include <unordered_map>
#include <vector>
#pragma GCC optimize("Ofast")
#include<bits/stdc++.h>
using namespace std;
/*
(\_/)                /\_/\         (o_o)
( ._.)   \(o_o)/    (-.-  )       /(   )\
/ >*                /< *< \        ^^ ^^
*/
#define DEBUG
#ifdef DEBUG
#define de(x) cout << (#x) << "=" << (x) << endl;
#define de2(x, y) cout << (#x) << " " << (#y) << " = " << (x) << " " << (y) << endl;
#else
#define de(x)
#define de2(x, y)
#endif
#define endl '\n'
#define fi(n) for(int i = 1;i <= n; ++i)
#define fi0(n) for(int i = 0;i < n; ++i)
#define fj(n) for(int j = 1;j <= n; ++j)
#define fj0(n) for(int j = 0;j < n; ++j)
#define all(x) (x).begin(), (x).end()
#define hello ios::sync_with_stdio(0); cin.tie(0);cout.tie(0);
#define world return 0;
#define int long long
#define F first
#define S second
typedef __int128 i128;
typedef vector<int> vi;
typedef pair<int, int> pii;
typedef long long ll;
typedef long double ld;

const int inf = 1e18;

void solve() {
    int n, m;
    cin >> n >> m;
    int ans = inf;

    vector<vector<pii>>adj(n + 5);

    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        if ((a == 1 && b == n) || (a == n && b == 1)) {
            ans = min(ans, c);
        }
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }

    priority_queue<pii, vector<pii>, greater<pii>>pq;
    vector<int>min1(n + 5, inf);
    min1[1] = 0;
    pq.push({0, 1});
    
    while (pq.size()) {
        auto [td, u] = pq.top(); pq.pop();
        if (min1[u] < td) continue;

        for (auto [v, d] : adj[u]) {
            int nd = max(d, td);
            if (nd >= min1[v]) continue;
            min1[v] = nd;
            pq.push({nd, v});
        }
    }
    vector<int>minn(n + 5, inf);

    pq.push({0, n});
    minn[n] = 0;
    while (pq.size()) {
        auto [td, u] = pq.top(); pq.pop();
        if (minn[u] < td) continue;

        for (auto [v, d] : adj[u]) {
            int nd = max(d, td);
            if (nd >= minn[v]) continue;
            minn[v] = nd;
            pq.push({nd, v});
        }
    }

    for (int u = 1; u <= n; u++) {
        for (auto [v, d] : adj[u]) {
            if (d >= max(min1[u], minn[v])) {
                ans = min(ans, d + max(min1[u], minn[v]));
            }
        }
    }

    cout << ans;
    
}

signed main() {
    // hello;
    //freopen("cpp/input.txt", "r", stdin);
    int t = 1;
    // cin >> t;
    while(t--) solve();
    return 0;
}
