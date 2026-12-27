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
ll a[N];
ll l;
int n;
int up[18][N];
void init(){
    for(int k=1;k<18;k++){
        for(int i=0;i<n;i++){
            up[k][i] = up[k-1][up[k-1][i]];
        }
    }
}
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>n;
    REP(i,0,n){
        cin>>a[i];
    }
    cin>>l;
    int j=1;
    for(int i=0;i<n;i++){
        if(j<=i) j=i+1;
        while(j<n&&a[i]+l>=a[j]) j++;
        up[0][i] = j-1;
    }
    init();
    int q;
    cin>>q;
    while(q--){
        int a,b;
        cin>>a>>b;
        a--,b--;
        if(a>b) swap(a,b);
        int p=a,ans=0;
        for(int k=17;k>=0;k--){
            if(up[k][p]<b){
                p = up[k][p];
                ans += (1<<k);          
            }
        }
        cout << ans+1 << '\n';
    }
}