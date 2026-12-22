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
vpll adj[N];

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    REP(i,0,m){
        ll u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back({v,2*w});
        adj[v].push_back({u,2*w});
    }
    priority_queue<pll,vpll,greater<pll>> pq;
    vl dist(n+1);
    vl done(n+1);
    REP(i,1,n+1){
        ll a;
        cin>>a;
        pq.push({a,i});
        dist[i]=a;
    }
    while(!pq.empty()){
        auto [dis,u] = pq.top();
        pq.pop();
        if(done[u]) continue;
        done[u]=1;
        for(auto [v,c]:adj[u]){
            if(dis+c<dist[v]){
                pq.push({dis+c,v});
                dist[v]=dis+c;
            }
        }
    }
    for(int i=1;i<=n;i++){
        cout << dist[i] << ' ';
    }
}