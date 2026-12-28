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
ll a[N];
//挑一段出來一定會有一個切點切在裡面,為了複雜度所以挑最短的那條,枚舉裡面的那幾個切點即可
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,t;
    cin>>n>>t;
    REP(i,0,n){
        cin>>a[i];     
    }
    vi len(n);
    while(t--){
        ll b;
        cin>>b;
        ll sum=0;
        int j=0;
        for(int i=0;i<n;i++){
            while(j<i+n&&sum+a[j%n]<=b){
                sum+=a[j%n];
                j++;
            }
            len[i] = j-i;
            sum -= a[i];
        }
        int i0=0;
        for(int i=1;i<n;i++){
            if(len[i]<len[i0]) i0 = i;
        }
        int L = len[i0];
        if(L==n){
            cout << 1 << '\n';
            continue;
        }
        int best = n;
        for(int s=i0;s<=i0+L;s++){
            int p=s,cnt=0;
            while(p<s+n){
                p+=len[p%n];
                cnt++;
            }
            best = min(best,cnt);
        }
        cout << best << '\n';
    }
}