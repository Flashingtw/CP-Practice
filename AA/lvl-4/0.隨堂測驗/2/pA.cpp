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
    int v;
    ll w;
    int c;
    bool operator<(const EDGE &oth) const {
        return w>oth.w;
    }
};

vector<EDGE> adj[N];

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m,C;
    cin>>n>>m>>C;
    REP(i,0,m){
        int u,v,w,c;
        cin>>u>>v>>w>>c;
        adj[u].push_back({v,w,c});
    }
    int s,q;
    cin>>s>>q;
    map<pii,ll> dist;
    map<pii,ll> done;
    dist[{s,-1}] = 0;
    priority_queue<EDGE> pq;
    pq.push({s,0,-1});
    while(!pq.empty()){
        auto [u,dis,col] = pq.top();
        pq.pop();
        if(done[{u,dis}]) continue;
        done[{u,dis}] = 1;
        for(auto [v,w,c]:adj[u]){
            if(col==c) continue;
            if(dist.find({v,c})==dist.end()||dis+w<dist[{v,c}]){
                dist[{v,c}] = dis+w;
                pq.push({v,dis+w,c});
            }
        }
    }
    vl ans(n+1,LINF);
    for(auto [a,b]:dist){
        ans[a.f] = min(ans[a.f],b);
    }
    while(q--){
        int a;
        cin>>a;
        if(ans[a]==LINF) cout << -1 << '\n';
        else cout << ans[a] << '\n';
    }
}
/*
S
*/