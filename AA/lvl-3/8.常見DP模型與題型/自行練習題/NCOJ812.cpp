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
int dp[1005][1005];
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int p,n,m;
    cin>>p>>n>>m;
    vi a(n+1),b(m+1);
    REP(i,1,n+1){
        cin>>a[i];
    }
    REP(i,1,m+1){
        cin>>b[i];
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            dp[i][j] = max({dp[i-1][j],dp[i][j-1],dp[i-1][j-1]+(a[i]==b[j])});
        }
    }
    vi ans;
    int i=n,j=m;
    while(i>0||j>0){
        if(i>0&&j>0&&(a[i]==b[j])&&dp[i-1][j-1]+1==dp[i][j]){
            ans.push_back(a[i]);
            i--,j--;
        }
        else if(i>0&&dp[i-1][j]==dp[i][j]){
            ans.push_back(a[i]);
            i--;
        }
        else if(j>0&&dp[i][j-1]==dp[i][j]){
            ans.push_back(b[j]);
            j--;
        }
    }
    reverse(ALL(ans));
    cout << ans.size() << '\n';
    for(int i:ans){
        cout << i << ' ';
    }
}