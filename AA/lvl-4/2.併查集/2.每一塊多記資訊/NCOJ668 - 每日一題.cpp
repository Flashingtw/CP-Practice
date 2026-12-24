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

multiset<int> ms;
struct DSU{
    int n;
    vi p,sz;
    DSU(int _sz) : n(_sz+1),p(_sz+1),sz(_sz+1,1) {
        iota(ALL(p),0);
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
        ms.erase(ms.find(sz[rx]));
        ms.erase(ms.find(sz[ry]));
        sz[ry]+=sz[rx];
        ms.insert(sz[ry]);
    }
};

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    DSU dsu(n+1);
    vi a(n+2);
    REP(i,1,n+1){
        cin>>a[i];
        if(a[i]){
            ms.insert(1);
            if(a[i-1]) dsu.merge(i,i-1);
        }
    }
    ll ans1=0,ans2=0;
    if(!ms.empty()){
        ans1+=*ms.begin();
        ans2+=*ms.rbegin();
    }
    REP(i,0,m){
        int c;
        cin>>c;
        if(!a[c]){
            a[c]=1;
            ms.insert(1);
            if(a[c-1]) dsu.merge(c,c-1);
            if(a[c+1]) dsu.merge(c,c+1);
        }
        if(!ms.empty()){
            ans1+=*ms.begin();
            ans2+=*ms.rbegin();
        }
    }
    cout << ans2 << '\n' << ans1 << '\n';
}