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
const int mod = 1e9+7;
const int MATRIX_SIZE=4;
ll A[2][4][4] = 
{{
    {0,0,0,1},
    {0,0,0,0},
    {1,0,1,0},
    {0,1,1,0}
}};
ll a[2][4]=
{{1,1,1,1}};
//a-2,0 a-2,1 a-1,0 a-1,1

void ADD(long long &x, long long v) {
    x = (x + v) % mod;
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    ll n;
    cin>>n;
    if(n<3){
        cout << n << '\n';
        return 0;
    }
    int now = 0, nxt = 1;
    n-=2;
    while(n) {
        if(n & 1) {
            memset(a[nxt], 0, sizeof(a[nxt]));
            for(int i = 0; i < MATRIX_SIZE; i++) {
                for(int j = 0; j < MATRIX_SIZE; j++) {
                    ADD(a[nxt][j], a[now][i] * A[now][i][j]);
                }
            }
        } else {
            memcpy(a[nxt], a[now], sizeof(a[now]));
        }
        memset(A[nxt], 0, sizeof(A[nxt]));   // 矩陣自己平方：2^j 步 → 2^(j+1) 步
        for(int i = 0; i < MATRIX_SIZE; i++) {
            for(int j = 0; j < MATRIX_SIZE; j++) {
                for(int k = 0; k < MATRIX_SIZE; k++) {
                    ADD(A[nxt][i][k], A[now][i][j] * A[now][j][k]);
                }
            }
        }
        n >>= 1;
        swap(now, nxt);
    }
    cout << (a[now][2]+a[now][3])%mod << '\n';
}