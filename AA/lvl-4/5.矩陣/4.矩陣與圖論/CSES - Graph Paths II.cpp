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
const ll LINF = 4e18;
typedef vvl mat;

mat operator*(const mat &a, const mat &b){
    int n = SZ(a);
    int m = SZ(b);
    int p = SZ(b[0]);
    mat c(n,vl(p,LINF));
    for(int i=0;i<n;i++){
        for(int k=0;k<m;k++){
            for(int j=0;j<p;j++){
                c[i][j] = min(c[i][j],a[i][k]+b[k][j]);
            }
        }
    }
    return c;
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m,k;
    cin>>n>>m>>k;
    mat res(1,vl(n,LINF));
    res[0][0] = 0;
    mat base(n,vl(n,LINF));
    REP(i,0,m){
        int a,b;
        ll c;
        cin>>a>>b>>c;
        a--,b--;
        base[a][b] = min(base[a][b],c);
    }
    while(k){
        if(k&1) res = res*base;
        base = base*base;
        k>>=1;
    }
    cout << (res[0][n-1]!=LINF?res[0][n-1]:-1) << '\n';
}