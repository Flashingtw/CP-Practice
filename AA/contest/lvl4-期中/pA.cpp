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
int a[3][N],b[N];
struct RMQ{
    int n;
    vvi mx;
    vvi mn;
    RMQ(int _n) : n(_n),mx(20,vi(_n+1)),mn(20,vi(_n+1)) {};
    void build(int arr[]){
        REP(i,0,n) mn[0][i] = mx[0][i] = arr[i];
    }
    void init(){
        for(int k=1,len=1;k<20;k++,len<<=1){
            for(int i=0;i+2*len<=n;i++){
                mx[k][i] = max(mx[k-1][i],mx[k-1][i+len]);
                mn[k][i] = min(mn[k-1][i],mn[k-1][i+len]);
            }
        }
    }
    int query_mx(int l,int r){
        int k = __lg(r-l);
        return max(mx[k][l],mx[k][r-(1<<k)]);
    }
    int query_mn(int l,int r){
        int k = __lg(r-l);
        return min(mn[k][l],mn[k][r-(1<<k)]);
    }
};
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m,q;
    cin>>n>>m>>q;
    RMQ rmq1(n);
    RMQ rmq2(m);
    RMQ rmq_p(n);
    RMQ rmq_n(n);
    for(int i=0;i<n;i++) {
        cin>>a[0][i];
        a[1][i] = (a[0][i]>=0?a[0][i]:INF);
        a[2][i]= (a[0][i]<=0?a[0][i]:-INF);
    }
    for(int i=0;i<m;i++) cin>>b[i];
    rmq1.build(a[0]);
    rmq1.init();
    rmq2.build(b);
    rmq2.init();
    rmq_p.build(a[1]);
    rmq_n.build(a[2]);
    rmq_p.init();
    rmq_n.init();
    REP(i,0,q){
        int l1,r1,l2,r2;
        cin>>l1>>r1>>l2>>r2;
        l1--;
        l2--;
        ll bmx = rmq2.query_mx(l2, r2);
        ll bmn = rmq2.query_mn(l2, r2);
        vi as = { rmq1.query_mn(l1,r1),rmq1.query_mx(l1,r1),rmq_p.query_mn(l1,r1),rmq_n.query_mx(l1,r1)};
        ll ans = -LINF;
        for(int v:as){
            if(v==INF||v==-INF) continue;
            ans = max(ans,min(1LL*v*bmx,1LL*v*bmn));
        }
        cout << ans << '\n';
    }
}