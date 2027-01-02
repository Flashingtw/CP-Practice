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
const int N = 2e5+5;

int up[20][N];
ll cost[20][N];
ll w[N];
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,q;
    cin>>n>>q;
    REP(i,0,n){
        cin>>w[i];
    }
    REP(i,1,n){
        cin>>up[0][i];
        up[0][i]--;
        cost[0][i] = w[up[0][i]];
    }
    for(int k=1;k<20;k++){
        for(int i=0;i<n;i++){
            up[k][i] = up[k-1][up[k-1][i]];
            cost[k][i] = cost[k-1][i]+cost[k-1][up[k-1][i]];
        }
    }
    while(q--){
        ll u,k;
        cin>>u>>k;
        u--;
        if(k<w[u]){
            cout << -1 << '\n';
            continue;
        }
        k-=w[u];
        for(int i=19;i>=0;i--){
            if(cost[i][u]<=k){
                k -= cost[i][u];
                u = up[i][u];
            }
        }
        cout << u+1 << '\n';
    }
}