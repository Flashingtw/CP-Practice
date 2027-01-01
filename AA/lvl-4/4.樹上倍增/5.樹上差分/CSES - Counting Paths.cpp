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
int d[N],up[20][N],tin[N],tout[N],dif[N];
int timer;
void dfs(int u,int pa){
    up[0][u] = pa;
    tin[u]=timer++;
    for(int v:adj[u]){
        if(v==pa) continue;
        dfs(v,u);
        dif[u]+=dif[v];
    }
    tout[u] = timer++;
}

bool chk(int a,int b){
    return tin[a]<=tin[b]&&tout[b]<=tout[a];
}
int lca(int a,int b){
    if(chk(a,b)) return a;
    swap(a,b);
    if(chk(a,b)) return a;
    for(int i=19;i>=0;i--){
        if(up[i][a]!=0&&!chk(up[i][a],b)) a = up[i][a];
    }
    return a = up[0][a];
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
    dfs(1,0);
    for(int k=1;k<20;k++){
        for(int i=1;i<=n;i++){
            up[k][i] = up[k-1][up[k-1][i]];
        }
    }

    REP(i,0,q){
        int a,b;
        cin>>a>>b;
        int z = lca(a,b);
        dif[a]++;
        dif[b]++;
        dif[z]--;
        dif[up[0][z]]--;
    }
    dfs(1,0);
    for(int i=1;i<=n;i++){
        cout << dif[i] << ' ';
    }
}