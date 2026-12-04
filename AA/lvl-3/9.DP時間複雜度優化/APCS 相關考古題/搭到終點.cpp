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
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m,p;
    cin>>n>>m>>p;
    vpii a(n);
    REP(i,0,n) cin>>a[i].s;
    REP(i,0,n) cin>>a[i].f;
    sort(ALL(a));
    map<int,int> rk;
    REP(i,0,n){
        rk[a[i].f]=rk[a[i].s]=0;
    }
    int cnt=0;
    rk[0]=rk[m]=0;
    for(auto &[a,b]:rk){
        b=++cnt;
    }
    int MX = rk.size();
    vl dp(MX+1);
    vl predp(MX+1);
    dp[rk[0]]=1;
    predp[rk[0]]=1;
    a.insert(a.begin(),make_pair(0,0));
    for(int i=1;i<=n;i++){
        for(int j=rk[a[i-1].f];j<rk[a[i].f];j++){
            predp[j] = predp[j-1]+dp[j];
        }
        dp[rk[a[i].f]] = (dp[rk[a[i].f]]+predp[rk[a[i].f]-1]-predp[rk[a[i].s]-1]+p)%p;
    }
    cout << dp[rk[m]] << '\n';
}
/*
important: 壓縮後需要多弄其他的
*/