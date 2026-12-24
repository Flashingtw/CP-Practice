#include <bits/stdc++.h>
using namespace std;
const int N=105;
vector<int>adj[N];
int vis[N];

void dfs(int u){
    for(int i:adj[u]){
        if(vis[i])continue;
        vis[i]=1;
        dfs(i);

    }
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    int n,m;
    cin>>n>>m;
    for(int i=0;i<m;i++){
        int a,b;
        cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        if(!vis[i]){
            vis[i]=1;
            dfs(i);
            ans++;
        }
    }
    cout<<ans;
}