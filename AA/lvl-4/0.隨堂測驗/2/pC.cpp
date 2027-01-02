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
struct EDGE{
    int u,v,c;
};
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    vector<EDGE> edg(m);
    for(auto &[u,v,c]:edg){
        cin>>u>>v>>c;
    }
    vl dist(n+1,LINF);
    dist[1]=0;
    vi p(n+1);
    REP(i,1,n){
        for(auto &[u,v,c]:edg){
            if(dist[u]!=LINF&&dist[u]+c<dist[v]){
                dist[v] = dist[u]+c;
                p[v] = u;
            }
        }
    }
    int st=-1;
    for(auto &[u,v,c]:edg){
        if(dist[u]!=LINF&&dist[u]+c<dist[v]){
            dist[v] = dist[u]+c;
            st = u;
            p[v] = u;
        }
    }
    if(st==-1){
        cout << "NO" << '\n';
        return 0;
    }
    REP(i,0,n) st = p[st];
    cout << "YES" << '\n';
    vi ans = {st};
    int cur = p[st];
    while(cur!=st){
        ans.push_back(cur);
        cur = p[cur];
    }
    ans.push_back(st);
    reverse(ALL(ans));
    for(int i:ans){
        cout << i << ' ';
    }
}
/*
A 
找到被負環影響的點後沒有先退n步再來回溯
*/