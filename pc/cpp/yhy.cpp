#include <climits>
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
#define int long long
typedef __int128 i128;
typedef vector<int> vi;
typedef pair<int, int> pii;
typedef long long ll;
typedef long double ld;

constexpr int N = 1e5;

struct Node{
    int l, r;
};

void solve(){
  int n; cin >> n;
  vector<ll>a(n+5,0);
  vector<ll>len(n+5,0);
  for(int i=1;i<=n;i++){
      cin>>a[i];
  }
  for(int i=2;i<=n;i++){
      cin>>len[i];
  }
  auto check=[&](ll mid){
      int l, r;
      l = a[1] - mid;
      r = a[1] + mid;
      for(int i=2;i<=n;i++){
          int tl = l - len[i];
          int tr = r - len[i];
          tl = max(tl, a[i] - mid);
          tr = min(tl, a[i] + mid);
          if (tl > tr) return false;
          l = tl;
          r = tr;
      }
      return true;
  };
  // check(13);
  ll l=4,r=1e9;
  while(l+1<r){
      auto mid=(l+r)>>1;
      if(check(mid)) r=mid;
      else l=mid;
      cout<<l<<' '<<r<<'\n';
  }
  cout<<r<<'\n';
}

signed main() {
    hello;
    //freopen("cpp/input.txt", "r", stdin);
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}
