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
const int N = 1e5+5;
vi adj[N];
int d[N],up[20][N];
void dfs(int u,int dep,int p){
    d[u] = dep;
    up[0][u] = p;
    for(int v:adj[u]){
        if(v==p) continue;
        dfs(v,dep+1,u);
    }
}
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
    REP(i,1,n){
        int a,b;
        cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1,0,0);
    for(int k=1;k<20;k++){
        for(int i=1;i<=n;i++){
            up[k][i] = up[k-1][up[k-1][i]];
        }
    }
    while(q--){
        int s,t,k;
        cin>>s>>t>>k;
        int z = lca(s,t);
        int d1 = d[s]-d[z];
        int d2 = d[t]-d[z];
        if(k<=d1) cout << adv(s,k) << '\n';
        else if(k<=d1+d2) cout << adv(t,d1+d2-k) << '\n';
        else cout << -1 << '\n'; 
    }
}