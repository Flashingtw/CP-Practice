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
    int n,q;
    cin>>n>>q;;
    vi a(n+1);
    REP(i,1,n+1){
        cin>>a[i];
    }
    vvpii qrs(n+1);
    vi ans(q);
    REP(i,0,q){
        int r,x;
        cin>>r>>x;
        qrs[r].push_back({x,i});
    }
    vi v;
    for(int i=1;i<=n;i++){
        if(v.empty()||v.back()<a[i]) v.push_back(a[i]);
        else {
            int idx = lower_bound(v.begin(),v.end(),a[i])-v.begin();
            v[idx] = a[i];
        }
        for(auto [x,asi]:qrs[i]){
            int ind = upper_bound(ALL(v),x)-v.begin();
            ans[asi] = ind;
        }
    }
    REP(i,0,q){
        cout << ans[i] << '\n';
    }
}