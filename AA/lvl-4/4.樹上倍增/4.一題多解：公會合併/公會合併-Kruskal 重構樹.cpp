#include <bits/stdc++.h>
using namespace std;

#define PB push_back
#define EB emplace_back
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
const ll LINF = (1LL<<62);
const int N = 2e5+5;

int p[2*N],up[20][2*N],d[2*N];
int rt[2*N],tim[2*N];
struct DSU{
    int n;
    vi p,sz;
    DSU(int _n) : n(_n),p(_n+1),sz(_n+1,1) {
        iota(ALL(p),0);
    };
    int f(int x){
        if(p[x]==x) return x;
        return p[x] = f(p[x]);
    }
    bool merge(int x,int y){
        int rx = f(x);
        int ry = f(y);
        if(rx==ry) return 0;
        if(sz[rx]>sz[ry]) swap(rx,ry);
        p[rx] = ry;
        sz[ry]+=sz[rx];
        return 1;
    }
};
int adv(int x,int k){
    for(int i=0;k>>i;i++){
        if((k>>i)&1){
            x = up[i][x];
        }
    }
    return x;
}

int lca(int u,int v){
    if(d[u]>d[v]) swap(u,v);
    v = adv(v,d[v]-d[u]);
    if(u==v) return u;
    for(int i=19;i>=0;i--){
        if(up[i][u]!=up[i][v]){
            u = up[i][u];
            v = up[i][v];
        }
    }
    return up[0][u];
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,q;
    cin>>n>>q;
    REP(i,1,n+1) rt[i]=i;
    int cur=n+1;
    DSU dsu(n);
    vpii query;
    
    REP(i,1,q+1){
        int t,u,v;
        cin>>t>>u>>v;
        if(t==1){
            if(t==1){
                int ru=dsu.f(u);
                int rv=dsu.f(v);
                if(ru==rv) continue;
                
                up[0][rt[ru]]=cur;
                up[0][rt[rv]]=cur;
                tim[cur]=i;
                dsu.merge(ru,rv);
                rt[dsu.f(ru)]=cur;

                cur++;
            }
        }
        else{
            if(dsu.f(u)==dsu.f(v)) query.push_back({u,v});
            else query.push_back({-1,-1});
        }
    }
    
    for(int i=cur-1;i>=1;i--){
        int par = up[0][i];
        if(par==0){
            up[0][i]=i;
            d[i]=0;
        }
        else{
            d[i]=d[par]+1;
        }
    }

    for(int k=1;k<20;k++){
        for(int i=1;i<cur;i++){
            up[k][i] = up[k-1][up[k-1][i]];
        }
    }

    for(auto [u,v]:query){
        if(u==-1) {
            cout << -1 << '\n';
            continue;
        }
        cout << tim[lca(u,v)] << '\n';
    }
}