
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


signed main() {
    // hello;
    //freopen("cpp/input.txt", "r", stdin);
    int t = 1;
    auto solve=[&](){
        ll n,m,k;
        cin>>n>>m>>k;
        string s;
        cin>>s;
        s='0'+s;
        vector<int>pre(n+5,0);
        for(int i=1;i<=n;i++){
            pre[i]=pre[i-1]+(s[i]=='0');
        }
        ll l=0,r=n+1;
        auto check=[&](ll len){
            vector<vector<vector<ll>>>dp(n+5,vector<vector<ll>>(7,vector<ll>(3,1e9)));
            dp[0][0][0]=0;
            for(int i=1;i<=n;i++){
                for(int j=0;j<=k;j++){
                    if(s[i]=='0') dp[i][j][0]=min({dp[i-1][j][2],dp[i-1][j][0],dp[i-1][j][1]});
                    if(s[i]=='1') dp[i][j][2]=min({dp[i-1][j][2],dp[i-1][j][0]}),dp[i][j][1]=dp[i-1][j][1];
                    if(i-len>=0&&j){
                        dp[i][j][1]=min(dp[i-len][j-1][0]+pre[i]-pre[i-len],dp[i][j][1]);
                    }

                }
            }
            // for(int i=1;i<=n;i++){
            //     for(int j=0;j<=k;j++){
            //         cout<<i<<' '<<j<<' '<<dp[i][j][0]<<' '<<dp[i][j][1]<<'\n';
            //     }
            // }
            //
            return min({dp[n][k][0],dp[n][k][1],dp[n][k][2]})<=m;
        };
        // check(3);
        while(l+1<r){
            auto mid=(l+r)>>1;
            if(check(mid)) l=mid;
            else r=mid;
        }
        if(l==0) cout<<-1<<'\n';
        else cout<<l<<'\n';

    };
    // cin >> t;
    while(t--) solve();
    return 0;
}
