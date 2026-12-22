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
const ll LINF = 1e18+9;
struct edge{
    int u,v,c;
};
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    vector<edge> edg(m);
    REP(i,0,m){
        int u,v,c;
        cin>>u>>v>>c;
        edg[i] = {u,v,-c};
    }
    vl dist(n+1,LINF);
    dist[1]=0;
    REP(i,0,n-1){
        for(auto [u,v,c]:edg){
            if(dist[u]!=LINF&&dist[u]+c<dist[v]){
                dist[v]=dist[u]+c;
            }
        }
    }
    for(auto [u,v,c]:edg){
        if(dist[u]!=LINF&&dist[u]+c<dist[v]){
            dist[v]=-LINF;
        }
    }
    REP(i,0,n-1){
        for(auto [u,v,c]:edg){
            if(dist[u]==-LINF){
                dist[v]=dist[u];
            }
        }
    }
    if(dist[n]<=-LINF) cout << -1 << '\n';
    else cout << -dist[n] << '\n';
}