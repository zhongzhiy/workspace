
#include<bits/stdc++.h>
#include <cstdlib>
#include <numeric>
#include <unordered_map>
#include <vector>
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
#define pr pair<ll,ll>
constexpr int N = 1e5+10;

struct Fenwick{
    int sz;
    vector<int> tr;
    Fenwick(int n):sz(n), tr(vector<int>(n+1)){}

    void update(int x){
        for(int p = x;p <= sz; p += p&-p){
            tr[p]++;
        }
    }

    int query(int x){
        int cnt = 0;
        for(int p = x; p > 0; p -= p&-p){
            cnt += tr[p];
        }
        return cnt;
    }
};

void solve(){
    int n; cin >> n;
    vector<int> a(n + 1);
    fi(n) cin >> a[i];

    auto cal = [&](int x)->int{
        vector<int> tp(x + 1);
        fi(x) tp[i] = a[i];
        int cnt = 0;
        for(int i = 1;i <= x; ++i){
            for(int j = 1;j <= x; ++j){
                if(tp[i] < tp[j]) {
                    swap(tp[i], tp[j]);
                    cnt++;
                }
            }
            for(int j=1;j<=x;j++){
                cout<<tp[j]<<" \n"[j==x];
            }
        }
        return cnt;
    };

    auto inv = [&](int x)->int{
        Fenwick tr(N);
        int cnt = 0;
        for(int i = x; i >= 1; --i){
            cnt += tr.query(a[i]-1);
            // de(cnt)
            tr.update(a[i]);
        }
        return cnt;
    };
    cal(n);
    ll base=0;
    // for(int k = 1;k <= n; ++k){
    //     if(a[1]<a[k]) swap(a[1],a[k]),base++;
    //     cout<<base<<' '<<cal(k)<<' '<<inv(k)<<'\n';
    // }
    // cout << endl;
}

signed main() {
    hello;
    ll t;
    cin>>t;
    while(t--) solve();
    return 0;
}
