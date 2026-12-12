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
vpii adj[N];
struct edg{
    int a,b,c;
};
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    vector<edg> edg(m);
    REP(i,0,m){
        int u,v,c;
        cin>>u>>v>>c;
        adj[u].push_back({v,c});
        adj[v].push_back({u,c});
        edg[i] = {u,v,c};
    }
    priority_queue<pll,vpll,greater<pll>> pq;
    vl dist(n+1,LINF);
    dist[1] = 0;
    pq.push({0,1});
    while(!pq.empty()){
        auto [d,u] = pq.top();
        pq.pop();
        if(d>dist[u]) continue;
        for(auto [v,c]:adj[u]){
            if(dist[v]>d+c){
                dist[v] = d+c;
                pq.push({d+c,v});
            }
        }
    }
    vi p(n+1);
    REP(i,0,m){
        auto [u,v,c] = edg[i];
        if(dist[u]+c==dist[v]&&!p[v]) p[v] = i+1;
        if(dist[v]+c==dist[u]&&!p[u]) p[u] = i+1;
    }
    REP(i,2,n+1){
        cout << p[i] << ' ';
    }
}