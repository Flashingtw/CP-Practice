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
const int N = 1005;
vpll adj[2*N];

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    int s,ed;
    cin>>s>>ed;
    int k;
    cin>>k;
    REP(i,0,k){
        int a;
        cin>>a;
        adj[a].push_back({a+n,0});
        adj[a+n].push_back({a,0});
    }
    REP(i,0,m){
        int a,b,t1,t2;
        cin>>a>>b>>t1>>t2;
        adj[a].push_back({b,t1});
        adj[b].push_back({a,t1});
        if(t2!=-1) {
            adj[a+n].push_back({b+n,t2});
            adj[b+n].push_back({a+n,t2});
        }
    }
    priority_queue<pll,vpll,greater<pll>> pq;
    vl dist(2*n+1,LINF);
    vi done(2*n+1);
    pq.push({0,s});
    dist[s]=0;
    while(!pq.empty()){
        auto [d,u] = pq.top();
        pq.pop();
        if(done[u]) continue;
        done[u]=1;
        for(auto [v,c]:adj[u]){
            if(d+c<dist[v]){
                dist[v] = d+c;
                pq.push({d+c,v});
            }
        }
    }
    cout << dist[ed] << '\n';
}