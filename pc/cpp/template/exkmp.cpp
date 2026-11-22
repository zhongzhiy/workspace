#include<bits/stdc++.h>
#include <vector>
using namespace std;

vector<int> exkmp(string s){
    int n = s.size();
    s = "#" + s;
    vector<int> z(n + 1);
    int l = 1, r = 0;
    for(int i = 2;i <= n; ++i){
        if(i > r) z[i] = 0;
        else z[i] = min(z[i-l+1], r-i+1);
        while(i+z[i] <= n && s[z[i]+1] == s[i+z[i]]) z[i]++;
        if(i + z[i] - 1 > r) l = i, r = i+z[i]-1;
    }
    return z;
}

int main(){
    string s; cin >> s;
    vector<int> z = exkmp(s);
}
