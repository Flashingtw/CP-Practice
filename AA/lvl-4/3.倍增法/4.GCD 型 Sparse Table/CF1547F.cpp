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
const int N = 4e5+10;
int n;
int st[20][N];

void init(){
    for(int k=1,len=1;k<20;k++,len<<=1){
        for(int i=0;i+len*2<=n;i++){
            st[k][i] = gcd(st[k-1][i],st[k-1][i+len]);
        }
    }
}

int query(int l,int r){
    int k = __lg(r-l);
    return gcd(st[k][l],st[k][r-(1<<k)]);
}
bool chk(int k){
    int gd = query(0,0+k+1);
    for(int i=1;i<n;i++){
        if(gd!=query(i,i+k+1)){
            return 0;
        }
    }
    return 1;
}
void solve() {
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>st[0][i];
        st[0][i+n] = st[0][i];
    }
    n*=2;
    init();
    n/=2;
    int l = 0,r=n,ans;
    while(l<=r){
        int mid = (l+r)/2;
        if(chk(mid)){
            ans = mid;
            r = mid-1;
        }
        else l = mid+1;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int t;
    cin>>t;
    while(t--) solve();
}