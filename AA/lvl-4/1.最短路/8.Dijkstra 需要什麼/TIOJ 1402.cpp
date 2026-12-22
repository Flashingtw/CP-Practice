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
int dx[] = {0,1,0,-1};
int dy[] = {1,0,-1,0};

int n,m;
void solve() {
    vvi h(n+1,vi(m+1));
    priority_queue<pll,vpll,greater<pll>> pq;
    vvl d(n+1,vl(m+1,LINF));
    vvi done(n+1,vi(m+1));
    REP(i,0,n){
        REP(j,0,m){
            cin>>h[i][j];
            if(i==0||i==n-1||j==0||j==m-1){
                pq.push({h[i][j],i*1000+j});
                d[i][j] = h[i][j];
            }
        }
    }
    ll ans=0;
    while(!pq.empty()){
        auto [dis,pos] = pq.top();
        pq.pop();
        int x = pos/1000;
        int y = pos%1000;
        if(done[x][y]) continue;
        done[x][y] = 1;
        ans+=dis-h[x][y];
        for(int dd=0;dd<4;dd++){
            int nx = x+dx[dd];
            int ny = y+dy[dd];
            if(nx<0||ny<0||nx>=n||ny>=m) continue;
            ll nv = max(dis, (ll)h[nx][ny]);
            if(nv<d[nx][ny]){
                d[nx][ny] = nv;
                pq.push({nv,nx*1000+ny});
            }
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    while(cin>>n>>m) solve();
}