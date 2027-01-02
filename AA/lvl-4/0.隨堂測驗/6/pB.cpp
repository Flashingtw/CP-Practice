#include <bits/stdc++.h>
using namespace std;

#define PB push_back
#define EB emplace_back
#define f first
#define s second
#define ALL(x) (x).begin(),(x).end()
#define RALL(x) (x).rbegin(),(x).rend()
#define SZ(x) (int)(x).size()
#define REP(i,a,b) for(int i=(a);i<(b);++i)
#define RREP(i,a,b) for(int i=(a);i>=(b);--i)
#define EACH(x,a) for(auto &x : a)

typedef long long ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef pair<int,ll> pil;
typedef pair<ll,int> pli;
typedef pair<double,double> pdd;
typedef pair<char,int> pci;
typedef pair<int,char> pic;

typedef vector<int> vi;
typedef vector<ll> vl;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;

typedef vector<vi> vvi;
typedef vector<vl> vvl;
typedef vector<vc> vvc;
typedef vector<vs> vvs;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;

const int INF = 1e9+9;
const ll LINF = 4e18+9;
const ll mod = 1e9+7;
const ll MOD = 998244353;

typedef vvl mat;

mat operator*(const mat &a,const mat &b){
    int n = SZ(a);
    int m = SZ(b);
    int p = SZ(b[0]);
    mat c(n,vl(p));
    for(int i=0;i<n;i++){
        for(int k=0;k<m;k++){
            for(int j=0;j<p;j++){
                c[i][j] = (c[i][j]+a[i][k]*b[k][j])%MOD;
            }
        }
    }
    return c;
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,q;
    cin>>n>>q;
    mat base(n,vl(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            char c;
            cin>>c;
            base[i][j] = c-'0';
        }
    }
    vector<mat> idx(61);
    idx[0] = base;
    for(int i=1;i<=60;i++){
        idx[i] = idx[i-1]*idx[i-1];
    }
    while(q--){
        mat res(1,vl(n));
        string s;
        cin>>s;
        for(int i=0;i<n;i++){
            res[0][i] = s[i]-'0';
        }
        ll k; 
        cin>>k;
        for(int i=0;k>>i;i++){
            if((k>>i)&1) res = res*idx[i];
        }
        ll ans=0;
        for(int i=0;i<n;i++){
            if(s[i]=='0') ans = (ans+res[0][i])%MOD;
        }
        cout << ans << '\n';
    }
}
/*
S
*/