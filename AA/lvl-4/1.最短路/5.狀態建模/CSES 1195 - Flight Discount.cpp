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
vpll adj[2*N];
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    REP(i,0,m){
        int u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back({v,w});
        adj[u].push_back({v+n,w/2});
        adj[u+n].push_back({v+n,w});
    }
    priority_queue<pll,vpll,greater<pll>> pq;
    pq.push({0,1});
    vl dist(2*n+1,LINF);
    vi done(2*n+1);
    dist[1]=0;
    while(!pq.empty()){
        auto [d,u] = pq.top();
        pq.pop();
        if(done[u]) continue;
        done[u]=1;
        for(auto [v,c]:adj[u]){
            if(d+c<dist[v]){
                pq.push({d+c,v});
                dist[v] = d+c;
            }
        }
    }
    cout << dist[2*n] << '\n';
}