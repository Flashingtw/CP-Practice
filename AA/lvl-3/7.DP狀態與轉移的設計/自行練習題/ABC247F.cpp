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
const int mod = 998244353;
vi adj[N];

ll f(int n){
    if(n==1) return 1;
    vvi dp(n+1,vi(2));
    dp[1][1] = 1;
    for(int i=2;i<=n;i++){
        dp[i][1] = (dp[i-1][0]+dp[i-1][1])%mod;
        dp[i][0] = dp[i-1][1];
    }
    ll ans = (dp[n][0]+dp[n][1])%mod;
    dp[1][1] = 0;
    dp[1][0] = 1;
    for(int i=2;i<=n;i++){
        dp[i][1] = (dp[i-1][0]+dp[i-1][1])%mod;
        dp[i][0] = dp[i-1][1];
    }
    return (ans + dp[n][1])%mod;
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n;
    cin>>n;
    vi a(n),b(n);
    REP(i,0,n) cin>>a[i];
    REP(i,0,n) cin>>b[i];
    REP(i,0,n){
        adj[a[i]].push_back(b[i]);
        adj[b[i]].push_back(a[i]);
    }
    vi vis(n+1);
    vi cnt;
    for(int i=1;i<=n;i++){
        if(vis[i]) continue;
        queue<int> q;
        q.push(i);
        vis[i]=1;
        int count=0;
        while(!q.empty()){
            int u = q.front();
            q.pop();
            count++;
            for(int v:adj[u]){
                if(vis[v]) continue;
                vis[v]=1;
                q.push(v);
            }
        }
        cnt.push_back(count);
    }
    ll ans=1;
    for(int i:cnt){
        ans = (ans*f(i))%mod;
    }
    cout << ans << '\n';
}