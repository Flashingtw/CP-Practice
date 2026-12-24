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
struct DSU{
    int n;
    vi sz,mx,mn,p;
    DSU(int _sz) : n(_sz),p(_sz+1),sz(_sz+1,1),mx(_sz+1),mn(_sz+1) {
        iota(ALL(p),0);
        iota(ALL(mx),0);
        iota(ALL(mn),0);
    };
    int f(int x){
        if(x==p[x]) return x;
        return p[x] = f(p[x]);
    }
    void merge(int x,int y){
        int rx = f(x);
        int ry = f(y);
        if(rx==ry) return;
        if(sz[rx]>sz[ry]) swap(rx,ry);
        p[rx] = ry;
        sz[ry] += sz[rx];
        mx[ry] = max(mx[ry],mx[rx]);
        mn[ry] = min(mn[ry],mn[rx]);
    }
    void q(int x){
        int rx = f(x);
        cout << mn[rx] << ' ' << mx[rx] << ' ' << sz[rx] << '\n';
    }
};
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    DSU dsu(n);
    REP(i,0,m){
        string s;
        cin>>s;
        if(s[0]=='u'){
            int u,v;
            cin>>u>>v;
            dsu.merge(u,v);
        }
        else{
            int v;
            cin>>v;
            dsu.q(v);
        }
    }
}