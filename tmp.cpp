#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll mod;

ll f(ll base, ll p){
    ll res=1;
    while(p>0){
        if(p&1) res = (res*base)%mod;
        base = (base*base)%mod;
        p>>=1;
    }
    return res;
}

string s;
ll ff(int idx){
    if(idx==0) return s[0]-'0';
    return (ff(idx-1)*10+(s[idx]-'0'))%mod;
}

int main(){
    ios::sync_with_stdio(0),cin.tie(0);
    ll y;
    cin>>s>>y>>mod;
    /*
    ll x=0;
    for(char c:s){
        x = (x*10)%mod;
        x = (x+(c-'0'))%mod;
    }
    */
    cout << f(ff(s.size()-1),y) << '\n';
}