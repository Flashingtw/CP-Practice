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
int sz[N],p[N],t[N];

int f(int x){
    while(p[x]) x = p[x];
    return x;
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,q;
    cin>>n>>q;
    for(int i=1;i<+n;i++){
        sz[i] = 1;
        t[i] = INF;
    }

    REP(i,1,n+1){
        int ty,x,y;
        cin>>ty>>x>>y;
        if(ty==1){
            x = f(x);
            y = f(y);
            if(x!=y){
                if(sz[x]>sz[y]) swap(x,y);
                p[x] = y;
                sz[y]+=sz[x];
                t[x]=i;
            }
        }
        else{
            if(f(x)==f(y)){
                int ans =0;
                while(x!=y){
                    if(t[x]<t[y]){
                        ans = t[x];
                        x = p[x];
                    }
                    else {
                        ans = t[y];
                        y = p[y];
                    }
                }
                cout << ans << '\n';
            }
            else cout << -1 << '\n';
        }
    }
}