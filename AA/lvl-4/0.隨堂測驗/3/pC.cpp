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

const int N = 1e5+5;

struct EDGE{
    int u,v,c;
    bool operator<(const EDGE &oth) const {
        return c<oth.c;
    }
};
int p[N];
int f(int x){
    if(p[x]==x) return x;
    return p[x] = f(p[x]);
}
bool merge(int x,int y){
    int rx = f(x);
    int ry = f(y);
    if(rx==ry) return 0;
    p[rx] = ry;
    return 1;
}
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    iota(p,p+n+1,0);
    vector<EDGE> edg;
    REP(i,0,m){
        int u,v,c;
        cin>>u>>v>>c;
        edg.push_back({u,v,c});
    }
    sort(ALL(edg));
    int ans=0;
    for(int i=0;i<m;){
        int j=i;
        while(j<m&&edg[j].c==edg[i].c) j++;
        REP(k,i,j){
            auto [u,v,c] = edg[k];
            if(f(u)!=f(v)) ans++;
        }
        REP(k,i,j){
            auto [u,v,c] = edg[k];
            if(merge(u,v)) ans--;
        }
        i = j;
    }
    cout << ans << '\n';
}
/*
Problem: https://aacpoj.com/problem/roadplan
Rating: C
Tags: MST, Kruskal, DSU, 分組處理

原本想法：
    統計每種權重的邊數，減去 MST 實際使用的邊數。

卡住的原因：
    誤以為所有與 MST 邊權重相同的邊，
    都有機會成為 MST 的一部分。

關鍵觀察：
    如果一條權重為 w 的邊，其兩端已經能透過
    權重嚴格小於 w 的邊連通，則不可能出現在任何 MST 中。

Invariant：
    判斷權重 w 的候選邊時，
    DSU 只能包含權重嚴格小於 w 的邊所形成的連通關係。

Implementation Bug：
    判斷候選邊後立即 merge，
    導致相同權重的邊互相影響，has == used。

下次如何想到：
    當相同權重的元素不應互相影響時，
    排序後分組處理，先統一查詢，再統一更新。

複習：
    1/5、1/16 獨立重寫
*/