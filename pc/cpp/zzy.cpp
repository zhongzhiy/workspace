#include <cassert>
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

constexpr int N = 1e5;

struct Node{
    int n, m, k;

    bool operator < (const Node& a) const{
        if(n != a.n) {
            return n < a.n;
        }
        if(m != a.m){
            return m < a.m;
        }
        return k < a.k;
    }
};

constexpr int M = 998244353;
map<Node, int> mp;

int cal(int n, int m, int k){
    if(mp.count({n, m, k})) return mp[{n, m, k}];
    


    int rem = 0;
    for(int i = 1;i <= m; ++i){
        rem += cal(n - i*m, m - 1, k - i);
        rem %= M;
    }
    return mp[{n, m, k}] = rem;
}


void solve(){
    int n, m; cin >> n >> m;

    vector<pii> a(m);
    fi0(m) cin >> a[i].F >> a[i].S;

    //check
    {
        int pref = 0, p = 0;
        for(int i = 0;i < m; ++i){
            int sum = a[i].S - pref;
            int cnt = a[i].F - p;
            if(cnt*(cnt-1)/2 < sum) {
                cout << 0 << endl;
                return;
            }
            pref = a[i].S;
            p = a[i].F;
        }
    }

    int pref = 0, p = 0;
    int ans = 1;


    for(int i = 0;i < m; ++i){
        int sum = a[i].S - pref;
        int cnt = a[i].F - p;

        int mx = sqrt(2*n);
        while(mx*(mx+1) > n) mx--;
        while((mx+1)*(mx+2) <= n) mx++;

        ans = (ans * cal(sum, mx, cnt)) % M;
    }
    // return;

    auto qpow = [&](int base, int exp)->int{
        int res = 1;
        while(exp){
            if(exp&1) res = (res * base) % M;
            base = (base * base) % M;
            exp >>=1;
        }
        return res;
    };

    // return;

    // assert(m-1 >= 0);
    // assert(n >= a[m-1].F);

    int rem_ = 0;
    if(m == 0) rem_ = n;
    else if(n - a[m-1].F) rem_ = n - a[m-1].F;

    if(rem_){
        int rem = qpow(2, rem_  - 1);
        ans =  (ans * rem) % M;
    }


    cout << ans << endl;
}

signed main() {
    hello;
    //freopen("cpp/input.txt", "r", stdin);
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}
