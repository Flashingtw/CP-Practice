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

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n;
    cin>>n;
    vpii a(n);
    vi L(n),R(n);
    REP(i,0,n){
        cin>>a[i].f>>a[i].s;
        L[i]=a[i].f;
        R[i]=a[i].s;
    }
    sort(ALL(a));
    sort(ALL(L)),sort(ALL(R));
    vi diff(n+2);
    for(int i=0;i<n;i++){
        int l = a[i].f;
        int r = a[i].s;
        int mn = lower_bound(ALL(R),l)-R.begin()+1;
        int mx = (lower_bound(ALL(L),r)-L.begin());
        diff[mn]++;
        diff[mx+1]--;
    }
    for(int i=1;i<=n;i++){
        diff[i]+=diff[i-1];
        cout << diff[i] << '\n';
    }
}
/*
C
算第i隻羊能成為的名次的上下界,然後差分
*/