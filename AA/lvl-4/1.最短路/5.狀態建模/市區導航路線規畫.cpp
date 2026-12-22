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

int g[505][505];
int d[505][505][4];
int vis[505][505][4];
int dx[] = {0,1,0,-1};
int dy[] = {-1,0,1,0};
struct state{
    int x,y,d;
};
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    int p,qq;
    cin>>p>>qq;
    int si,sj;
    cin>>si>>sj;
    REP(i,0,p){
        int a,b;
        cin>>a>>b;
        g[a][b]=1;
    }
    REP(i,0,qq){
        int a,b;
        cin>>a>>b;
        g[a][b]=2;
    }
    queue<state> q;
    REP(i,0,4){
        q.push({0,0,i});
        vis[0][0][i]=1;
    }
    while(!q.empty()){
        auto [x,y,dir] = q.front();
        q.pop();
        if(x==si&&y==sj){
            cout << d[x][y][dir] << '\n';
            return 0;
        }
        for(int dd=0;dd<4;dd++){
            if((dir+2)%4==dd) continue;
            if(g[x][y]==2&&(dir+1)%4==dd) continue; 
            int nx = x+dx[dd];
            int ny = y+dy[dd];
            if(nx<0||nx>=n||ny<0||ny>=m||g[nx][ny]==1||vis[nx][ny][dd]) continue;
            q.push({nx,ny,dd});
            d[nx][ny][dd] = d[x][y][dir]+1;
            vis[nx][ny][dd] = 1;
        }
    }
}
//實作細節挺炸裂