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
vpii adj[N];
int up[20][N],mx[20][N],d[N],vis[N];
void bfs(int st){
    vi q;
    up[0][st] = st;
    vis[st] = 0;
    d[st]=0;
    for(int k=0;k<q.size();k++){
        int u = q[k];
        for(auto [v,c]:)
    }
}
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,q;
    cin>>n>>q;
    for(int i=1;i<=n;i++){
        p[i]=i;
        sz[i]=1;
    }
    vpii query;
    REP(i,0,q){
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
            query.push_back({u,v});
        }
    }

}