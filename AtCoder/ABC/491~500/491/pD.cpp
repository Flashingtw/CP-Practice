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
    vi a(n);
    ll ans=0;
    for(int i=0;i<n;i++){
        cin>>a[i];
        ans+=a[i];
    }
    sort(ALL(a));
    int q;
    cin>>q;
    ll cur=ans;
    ll add=0;
    int idx=0;
    ll val=0;
    while(q--){
        ll x;
        cin>>x;
        add+=x;
        val = max(0LL,val+x);
        while(idx<n&&a[idx]<-add){
            cur-=a[idx];
            idx++;
        }
        cout << val*idx+cur+(n-idx)*add << '\n';
    }
}