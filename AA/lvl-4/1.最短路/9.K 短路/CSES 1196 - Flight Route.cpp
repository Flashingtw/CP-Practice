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
vpll adj[N];

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m,k;
    cin>>n>>m>>k;
    REP(i,0,m){
        ll u,v,c;
        cin>>u>>v>>c;
        adj[u].push_back({v,c});
    }
    priority_queue<pll,vpll,greater<pll>> pq;
    pq.push({0,1});
    vvl dist(n+1);
    while(!pq.empty()){
        auto [dis,u] = pq.top();
        pq.pop();
        if(dist[u].size()>k-1) continue;
        dist[u].push_back(dis);
        for(auto [v,c]:adj[u]){
            pq.push({dis+c,v});
        }
    }
    for(int i=0;i<k;i++) cout << dist[n][i] << ' ';
}