#include <bits/stdc++.h>
using namespace std;
const int N = 505;

int a[N][N];
char m[N][N];
long long dp[N];
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n;
    cin>>n;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            cin>>m[i][j]>>a[i][j];
        }
    }
    dp[1] = 1;
    for(int i=2;i<=n;i++){
        dp[i] = 9e18+1;
        for(int j=1;j<i;j++){
            if(m[j][i]=='+'){
                dp[i] = min(dp[i],dp[j]+a[j][i]);
            }
            else{
                dp[i] = min(dp[i],dp[j]*a[j][i]);
            }
        }
    }
}