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
/*
也可以先gcd稀疏表然後在上面二分搜 因為固定右端點,左端點越旁邊gcd只會越來越小,而且gcd最多30種 所以從r開始每次二分搜找到最旁邊的 然後再把指標移動到最旁邊的左邊一格
就可以做了, 但寫起來特別麻煩
*/
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n;
    cin>>n;
    map<ll,ll> mp;
    map<ll,ll> ans;
    REP(i,0,n){
        map<ll,ll> nxt;
        int a;
        cin>>a;
        for(auto [x,v]:mp) nxt[gcd(x,a)] += v;
        nxt[a]++;
        mp.swap(nxt);
        for(auto [x,v]:mp) ans[x] += v;
    }
    int q;
    cin>>q;
    REP(i,0,q){
        int a;
        cin>>a;
        cout << ans[a] << '\n';
    }
}