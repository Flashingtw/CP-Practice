#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
vector<int> adj[N];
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
    queue<int> q;
    vector<int> vis(n+1);
    vector<int> dist(n+1);
    q.push(1);
    vis[1]=1;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v:adj[u]){
            if(vis[v]==1)continue;
            q.push(v);
            vis[v]=1;
            dist[v]=dist[u]+1;
        }
    }
}