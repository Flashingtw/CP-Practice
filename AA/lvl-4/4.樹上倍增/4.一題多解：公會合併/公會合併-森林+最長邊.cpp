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
const ll LINF = (1LL<<62);
const int N = 2e5+5;

int p[N],sz[N];
int n,q;
vpii adj[N];
int up[20][N],mx[20][N],d[N],vis[N];

int f(int x){
    if(x==p[x]) return x;
    return p[x] = f(p[x]);
}

bool merge(int x,int y){
    int rx = f(x);
    int ry = f(y);
    if(rx==ry) return 0;
    if(sz[rx]>sz[ry]) swap(rx,ry);
    p[rx] = ry;
    sz[ry] += sz[rx];
    return 1;
}

void bfs(int st){
    vi q;
    up[0][st] = st;
    vis[st] = 1;
    d[st]=0;
    q.push_back(st);
    for(int k=0;k<q.size();k++){
        int u = q[k];
        for(auto [v,c]:adj[u]){
            if(vis[v]) continue;
            q.push_back(v);
            vis[v] = 1;
            up[0][v] = u;
            mx[0][v] = c;
            d[v] = d[u]+1;
        }
    }
}

void build(){
    for(int i=1;i<=n;i++){
        if(!vis[i]) bfs(i);
    }
    for(int k=1;k<20;k++){
        for(int i=1;i<=n;i++){
            up[k][i] = up[k-1][up[k-1][i]];
            mx[k][i] = max(mx[k-1][i],mx[k-1][up[k-1][i]]);
        }
    }
}

int adv(int x,int k,int &res){
    for(int i=0;k>>i;i++){
        if((k>>i)&1){
            res = max(res,mx[i][x]);
            x = up[i][x];
        }
    }
    return x;
}

int lca(int u,int v){
    int res=0;
    if(d[u]>d[v]) swap(u,v);
    v = adv(v,d[v]-d[u],res);
    if(u==v) return res;
    for(int i=19;i>=0;i--){
        if(up[i][u]!=up[i][v]){
            res = max({res,mx[i][u],mx[i][v]});
            u = up[i][u];
            v = up[i][v];
        }
    }
    return max({res,mx[0][u],mx[0][v]});
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>n>>q;
    for(int i=1;i<=n;i++){
        p[i]=i;
        sz[i]=1;
    }
    vpii query;
    REP(i,1,q+1){
        int t;
        cin>>t;
        int u, v;
        cin>>u>>v;
        if(t==1){
            if(merge(u,v)){
                adj[u].push_back({v,i});
                adj[v].push_back({u,i});
            }
        }
        else{
            if(f(u)!=f(v)) query.push_back({-1,-1});
            else query.push_back({u,v});
        }
    }
    build();
    for(auto [u,v]:query){
        if(u==-1) cout << -1 << '\n';
        else cout << lca(u,v) << '\n';
    }
}