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
vi adj[20];
int dp[1<<20];
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n;
    cin>>n;
    vpii a(n);
    REP(i,0,n){
        cin>>a[i].f>>a[i].s;
    }
    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            if(a[i].f==a[j].f){
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
            else if(a[i].s==a[j].s){
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }
    for(int mask=1;mask<(1<<n);mask++){
        for(int i=0;i<n;i++){
            if(dp[mask]) continue;
            if((mask>>i)&1){
                for(int v:adj[i]){
                    if((mask>>v)&1){
                        int newmask = (mask^(1<<i))^(1<<v);
                        if(!dp[newmask]){
                            dp[mask] = 1;
                        }
                    }
                }
            }
        }
    }
    cout << (dp[(1<<n)-1]?"Takahashi":"Aoki") << '\n';
}