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
const int N = 1e6+5;
const int LOG = 20;
ll a[2*N];
int up[LOG+1][2*N];
void init(int n){
    for(int k=1;k<=LOG;k++){
        for(int i=0;i<=2*n;i++){
            up[k][i] = up[k-1][up[k-1][i]];
        }
    }
}
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,t;
    cin>>n>>t;
    REP(i,0,n){
        cin>>a[i];
        a[i+n]=a[i];        
    }
    while(t--){
        ll b;
        cin>>b;
        ll sum=0;
        int j=0;
        for(int i=0;i<2*n;i++){
            if(j<i) j=i;
            while(j+1<2*n&&sum+a[j]<=b){
                sum+=a[j+1];
                j++;
            }
            up[0][i] = j;
            sum-=a[i];
        }
        up[0][2*n]=2*n;
        init(n);
        
    }
}