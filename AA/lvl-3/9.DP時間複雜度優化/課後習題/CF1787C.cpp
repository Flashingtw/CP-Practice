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

void solve() {
    int n;
    ll s;
    cin>>n>>s;
    vl a(n+1);
    vl mn(n+1),mx(n+1);
    REP(i,1,n+1){
        cin>>a[i];
        if(a[i]>=2*s){
            mn[i] = s;
            mx[i] = a[i]-s;
        }
        else{
            mn[i] = max(0LL,a[i]-s);
            mx[i] = min(a[i],s);
        }
    }
    vvl dp(n+1,vl(2));
    dp[2][0] = a[1]*mn[2];
    dp[2][1] = a[1]*mx[2];
    for(int i=3;i<n;i++){
        dp[i][0] = min(dp[i-1][0]+(a[i-1]-mn[i-1])*mn[i],dp[i-1][1]+(a[i-1]-mx[i-1])*mn[i]);
        dp[i][1] = min(dp[i-1][0]+(a[i-1]-mn[i-1])*mx[i],dp[i-1][1]+(a[i-1]-mx[i-1])*mx[i]);
    }
    cout << min(dp[n-1][0]+(a[n-1]-mn[n-1])*a[n],dp[n-1][1]+(a[n-1]-mx[n-1])*a[n]) << '\n';
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int t;
    cin>>t;
    while(t--) solve();
}

/*
CF1787C - Remove the Bracket
核心：數學化簡 + 候選端點性質 + 線性 DP

==================== 1. 從限制找性質 ====================

對每個 i (2 <= i < n)，需要選擇 xi, yi，滿足：

    xi + yi = ai
    (xi - s) * (yi - s) >= 0
    xi, yi >= 0

觀察：兩數相乘 >= 0，代表兩者同號或至少一個為 0。

因此合法情況只有：

    A. xi >= s 且 yi >= s
    B. xi <= s 且 yi <= s

再利用 xi + yi = ai，分類討論。

(1) ai >= 2*s

    s <= xi <= ai-s

(2) ai < 2*s

    max(0, ai-s) <= xi <= min(ai, s)

所以每個 xi 的合法值形成一段連續區間。

思考關鍵：
    先找出可行範圍，再研究是否需要枚舉所有可行值。


==================== 2. 為什麼只需要考慮端點？ ====================

原本的目標函數：

    F = a1*x2 + y2*x3 + ... + y[n-1]*an

代入 yi = ai-xi：

    F = a1*x2
        + (a2-x2)*x3
        + (a3-x3)*x4
        + ...
        + (a[n-1]-x[n-1])*an

固定其他所有變數，只觀察某個 xi。

對於內部位置，與 xi 有關的部分為：

    y[i-1]*xi + (ai-xi)*x[i+1]

整理：

    = xi*(y[i-1]-x[i+1]) + ai*x[i+1]

也就是：

    F = C + k*xi

其中 C、k 在其他變數固定時都是常數。

因此 F 對 xi 是一次函數！

    k > 0 -> xi 越小越好
    k < 0 -> xi 越大越好
    k = 0 -> 任意 xi 都一樣好

首尾附近的位置也同樣具有線性性質。

結論：
    一次函數在閉區間上的最小值，一定可由端點取得。

    所以一定存在一組最優解，
    使得每個 xi 都取合法範圍的最小值或最大值。

證明方式：
    從任意最優解出發，固定其他變數，
    逐一將 xi 改成某個不會增加 F 的合法端點。
    最後就能得到所有 xi 都在端點上的最優解。

重要觀念：
    不需要證明所有最優解都在端點。
    只需要證明「存在」這樣的最優解即可。

這讓每個位置從 O(ai) 種選擇縮小成最多 2 種。


==================== 3. 從目標函數設計 DP ====================

現在每個位置只需要考慮兩種選擇：

    x[i][0] = xi 的合法最小值
    x[i][1] = xi 的合法最大值

觀察目標函數：

    F = a1*x2 + y2*x3 + ... + y[n-1]*an

每項花費只和相鄰兩個位置的選擇有關。

因此從左到右處理時，只需要記住：
    「前一個位置選了哪個端點？」

定義：

    dp[i][0/1]

表示：
    已處理到第 i 個位置，
    且 xi 選擇對應的端點時，
    前面已確定的乘積總和的最小值。

為什麼狀態充分？

    下一項花費是 y[i-1]*xi。

    y[i-1] 只取決於前一個位置的選擇，
    更早的決策影響已經被 dp[i-1] 記錄。

    所以不用保存整條選擇序列。

==================== 8. 這題最值得記住的思考流程 ====================

1. 看到限制式，先研究合法解的範圍。

2. 發現合法值很多時，不要直接枚舉，
   先問：是否存在少數候選值就足夠？

3. 固定其他所有變數，只研究一個變數，
   檢查目標函數對它的變化。

4. 發現目標函數對 xi 是一次函數，
   因此可以證明只考慮合法區間端點。

5. 每個位置只剩兩種選擇，
   再研究相鄰位置之間如何產生花費。

6. 發現新花費只依賴前一個位置，
   因此設計 dp[i][0/1]。

7. 最後回到原始目標函數，
   分別檢查第一項、一般項、最後一項。

==================== 核心知識節點 ====================

- 可行解範圍分析
- 不等式與符號分類
- 固定其他變數（單變數分析）
- 一次函數的端點最優性
- 候選值縮減與正確性證明
- DP 狀態充分性
- 相鄰決策 DP
- 邊界初始化與答案收尾

最重要的一句話：

    當某個變數有很多合法選擇時，
    先研究目標函數對該變數的性質，
    再決定是否需要枚舉所有選擇。

*/
