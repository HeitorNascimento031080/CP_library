#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define f first
#define s second
#define arr tuple<int, int , int>
// #define double long double
const int MAXN = 1e5;
// bool isprime[33];
// vector<int> nums;

bool vis[MAXN];
vector<int> adj[MAXN];
void dfs(int u, stack<int>& o){
    o.push(u);
    vis[u]=1;
    for(auto v: adj[u]){
        if(!vis[v]){
            dfs(v, o);
        } 
    } 
}

void solve(){
    int n, m; cin>>n>>m;
    for(int i=0; i<m; i++){
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<stack<int>> ab;
    priority_queue<pii> pq;
    int id =0;
    for(int i=0; i<n; i++){
        stack<int> j;
        if(!vis[i]){
            dfs(i, j);
            if(!j.empty()){
                ab.push_back(j);
                pq.push({(int)j.size(), id});
                id++;
            } 
        }
    }
    vector<pii> ans;
    while(pq.size()>1){
        queue<pii> q;
        pii x = pq.top(); pq.pop(); //pr
        pii y = pq.top(); pq.pop(); //se
        x.f--; y.f--;
        if(x.f) q.push(x);
        if(y.f) q.push(y);
        int nu = ab[x.s].top(); ab[x.s].pop();
        int ni = ab[y.s].top(); ab[y.s].pop();
        ans.push_back({nu, ni});
        while(!q.empty()){
            pq.push(q.front());
            q.pop();
        }
    }
    cout<<ans.size()<<"\n";
    for(auto& [u,v]:ans) cout<<u<<" "<<v<<"\n";
}

signed main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(8);
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif
    int t =1;
    // cin>>t;
    while(t--){
        solve();
    }
    return 0;
}