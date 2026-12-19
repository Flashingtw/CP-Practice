#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 2e5+5;
ll a[N];
int n,k;

bool chk(ll tar){
    ll sum=0;
    int cnt=1;    
    for(int i=1;i<=n;i++){
        if(a[i]>tar) return 0;
        if(sum+a[i]>tar){
            sum = a[i];
            cnt++;
        }
        else sum+=a[i];
    }
    return cnt<=k;
}

int main(){
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    ll l=1,r=1e18;
    ll ans=0;
    while(l<=r){
        ll mid = l+((r-l)/2);
        if(chk(mid)){
            ans = mid;
            r = mid-1;
        }
        else{
            l = mid+1;
        }
    }
    cout << ans << '\n';
}