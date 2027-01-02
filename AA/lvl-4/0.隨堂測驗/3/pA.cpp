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

const int N = 1e5+5;

struct EDGE{
    int u,v;
    ll c;
    bool operator<(const EDGE &oth) const {
        return c<oth.c;
    }
};

int p[N],sz[N];
int f(int x){
    if(p[x]==x) return x;
    return p[x] = f(p[x]);
}
bool merge(int x,int y){
    int rx = f(x);
    int ry = f(y);
    if(rx==ry) return 0;
    p[rx] = ry;
    sz[ry]+=sz[rx];
    return 1;
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n;
    cin>>n;
    iota(p,p+n+1,0);
    fill(sz,sz+n+1,1);
    vector<EDGE> edg;
    REP(i,1,n){
        int u,v;
        ll c;
        cin>>u>>v>>c;
        edg.push_back({u,v,c});
    }
    sort(ALL(edg));
    ll ans=0;
    for(auto [u,v,c]:edg){
        ll cnt = 1LL*sz[f(u)]*sz[f(v)];
        merge(u,v);
        ans = ans+cnt*c;
    }
    cout << ans << '\n';
}
/*
S
*/