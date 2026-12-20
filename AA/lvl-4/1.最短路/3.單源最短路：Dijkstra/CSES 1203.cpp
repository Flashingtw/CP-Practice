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
int n,m;

void dij(vvpll &adj,vl &d,int st){
    priority_queue<pll,vpll,greater<pll>> pq;
    pq.push({0,st});
    d[st]=0;
    vi done(n+1);
    while(!pq.empty()){
        auto [dis,u] = pq.top();
        pq.pop();
        if(done[u]) continue;
        done[u] = 1;
        for(auto [v,c]:adj[u]){
            if(dis+c<d[v]){
                pq.push({dis+c,v});
                d[v] = dis+c;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>n>>m;
    vvpll adj(n+1);
    vvpll readj(n+1);
    vector<array<ll,3>> edg(m);
    for(auto &[u,v,w]:edg){
        cin>>u>>v>>w;
        adj[u].push_back({v,w});
        readj[v].push_back({u,w});
    }
    vl dis1(n+1,LINF),disn(n+1,LINF);
    dij(adj,dis1,1);
    dij(readj,disn,n);
    vi rnk;
    for(int i=1;i<=n;i++){
        if(dis1[i]<LINF&&disn[i]<LINF&&dis1[i]+disn[i]==dis1[n]) rnk.push_back(i);
    }
    vi in(n+1),out(n+1);
    for(auto &[u,v,w]:edg){
        if(dis1[u]<LINF&&disn[v]<LINF&&dis1[u]+disn[v]+w==dis1[n]){
            out[u]++;
            in[v]++;
        }
    }
    sort(ALL(rnk),[&](auto &a,auto &b){return dis1[a]<dis1[b];});
    int cur=0;
    vi ans;
    for(int i=0;i<SZ(rnk);){
        int j=i;
        while(j<SZ(rnk)&&dis1[rnk[j]]==dis1[rnk[i]]) j++;
        for(int k=i;k<j;k++) cur-=in[rnk[k]];
        if(cur==0&&j-i==1) ans.push_back(rnk[i]);
        for(int k=i;k<j;k++) cur+=out[rnk[k]];
        i=j;
    }
    sort(ALL(ans));
    cout << ans.size() << '\n';
    EACH(i,ans){
        cout << i << (i!=ans.back()?' ':'\n');
    }
}