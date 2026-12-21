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

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,q;
    cin>>n>>q;

    vi l(n),r(n);
    REP(i,0,n){
        cin>>l[i]>>r[i];
    }

    sort(ALL(l));
    sort(ALL(r));

    while(q--){
        int st,e;
        cin>>st>>e;

        int a = upper_bound(ALL(r),st)-r.begin();
        int b = l.end()-lower_bound(ALL(l),e);

        cout << a+b << '\n';
    }
}
/*
原本想法：
差分 + 前綴和，維護每個時間點的使用數量。

問題：
差分會失去教室的身分資訊，
無法得知整段時間內有多少間不同的教室被使用。

關鍵轉換：
全程空閒 = 兩個區間沒有交集。

Ri <= S || Li >= E

由於兩個條件互斥，可以分開統計後直接相加。

更重要的是：
每個條件只涉及一個端點，
因此不需要保留左右端點的配對關係。

將左右端點分別排序，二分搜即可。

下次遇到區間計數問題：
1. 先將區間關係轉換成不等式。
2. 觀察條件是 AND 還是 OR。
3. 判斷能否將不同維度拆開獨立計算。
*/