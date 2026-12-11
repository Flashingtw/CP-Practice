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

void solve() {
    int n;
    ll x;
    cin>>n>>x;
    vl a(n+1);
    REP(i,1,n+1){
        cin>>a[i];
    }
    vc ans(n+1);
    for(int i=1;i<=n;i++){
        if(a[i]>=a[i-1]) {
            ans[i] = '-';
            continue;
        }
        if(a[i]*x>=a[i-1]&&(a[i]*x<=a[i]+x||a[i]+x<a[i-1])){
            ans[i] = '*';
            a[i]*=x;
        }
        else if(a[i]+x>=a[i-1]){
            ans[i] = '+';
            a[i]+=x;
        }
        else {
            cout << -1 << '\n';
            return;
        }
    }
    REP(i,1,n+1){
        cout << ans[i];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int t;
    cin>>t;
    while(t--) solve();
}