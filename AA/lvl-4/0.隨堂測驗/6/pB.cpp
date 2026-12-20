#include <bits/stdc++.h>
using namespace std;

#define PB push_back
#define EB emplace_back
#define f first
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
int MATRIX_SIZE;
int matr[105][105];
ll A[2][105][105];
ll a[2][105];
int nn,q;

void ADD(long long &x, long long v) {
    x = (x + v) % mod;
}

void query(){
    string s;
    ll n;
    cin>>s>>n;
    for(int i=0;i<nn;i++){
        if(s[i]=='1') a[0][i] = 1;
        else a[0][i] = 0;
    }
    for(int i=0;i<nn;i++){
        for(int j=0;j<nn;j++){
            A[0][i][j] = matr[i][j];
        }
    }
    int now = 0, nxt = 1;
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
    ll ans=0;
    for(int i=0;i<nn;i++){
        if(s[i]=='0'){
            ADD(ans,a[now][i]);
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>nn>>q;
    MATRIX_SIZE=nn;
    for(int i=0;i<nn;i++){
        for(int j=0;j<nn;j++){
            char c;
            cin>>c;
            matr[i][j] = c-'0';
        }
    }
    while(q--){
        query();
    }
}