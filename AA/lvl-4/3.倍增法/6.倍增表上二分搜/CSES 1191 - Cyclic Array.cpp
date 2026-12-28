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
const int N = 2e5+5;
ll a[2*N];
int up[20][2*N];
/*
每次從高往低如果剩下的都會超過i+n代表這可以切成一整段所以最後再+1
直線陣列：O(n)算 , 環狀：複製一份到後面枚舉切點
*/
void build(int n){
    for(int k=1;k<20;k++){
        for(int i=0;i<=n;i++){
            up[k][i] = up[k-1][up[k-1][i]];
        }
    }
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n;
    ll k;
    cin>>n>>k;
    REP(i,0,n){
        cin>>a[i];
        a[i+n]=a[i];
    }
    int j=0;
    ll cur=0;
    REP(i,0,2*n){
        if(j<=i) {
            j=i+1;
            cur = a[i];
        }
        while(j<2*n&&cur+a[j]<=k) {
            cur+=a[j];
            j++;
        }
        up[0][i] = j;
        cur-=a[i];
    }
    up[0][2*n] = 2*n;
    build(2*n);
    int ans=INF;
    for(int i=0;i<n;i++){
        int p=i,cnt=0;
        for(int k=18;k>=0;k--){
            if(up[k][p]<i+n){
                cnt+=(1<<k);
                p = up[k][p];
            }
        }
        ans = min(ans,cnt+1);
    }
    cout << ans << '\n';
}