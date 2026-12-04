#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pii pair<int,int>
#define f first
#define s second
#define vvi vector<vector<int>>
#define pqueue priority_queue<int, vector<int>, greater<int>>
const int MAXN = 1e5+5;
const int INF_mx = 0x3f3f3f3f3f3f3f3f;
const int mod = 998244353;

int pai[MAXN];
int sz_dsu[MAXN];
int comps;
vector<int> hist;
vector<int> adj[MAXN];
int eu[MAXN], ev[MAXN], ans[MAXN];
int sub[MAXN], big[MAXN], tin[MAXN], tout[MAXN], ord[MAXN], timer = 0;

void init_dsu(int k){
    comps = k;
    hist.clear();
    for(int i=1; i<=k; i++){
        pai[i]=i;
        sz_dsu[i]=1;
    } 
}

int find(int x){
    while(pai[x]!=x) x=pai[x];
    return x;
}

void uni(int a, int b){
    a =find(a); b=find(b);
    if(a==b) return;
    if(sz_dsu[a]<sz_dsu[b]) swap(a, b);
    pai[b] = a;
    sz_dsu[a]+=sz_dsu[b];
    comps--;
    hist.push_back(b);
}

void rollback(int snap){
    while((int)hist.size()>snap){
        int b = hist.back(); hist.pop_back();
        int a = pai[b];
        sz_dsu[a]-=sz_dsu[b];
        pai[b] =b;
        comps++;
    }
}



void dfs_sz(int u){
    sub[u]=1;
    tin[u] = ++timer;
    ord[timer]=u;
    for(int v:adj[u]){
        dfs_sz(v);
        sub[u]+=sub[v];
        if (sub[v]>sub[big[u]]) big[u]=v;
    }
    tout[u]=timer;
}

void add_node(int u){ 
    if (eu[u]) uni(eu[u], ev[u]);
}

void dfs(int u, bool keep){
    int snap=hist.size();
    for(int v:adj[u])
        if(v!=big[u]) dfs(v, false);
    if(big[u]) dfs(big[u], true);

    add_node(u);
    for(int v:adj[u]){
        if(v==big[u]) continue;
        for(int t = tin[v]; t<=tout[v]; t++)
            add_node(ord[t]);
    }
    ans[u] = comps;
    if (!keep) rollback(snap);
}

void solve(){
    int n, k;
    cin>>n>>k;
    for(int i=2; i<=n; i++){
        int p; cin>>p;
        adj[p].push_back(i);
    }
    for(int i=1; i<=n; i++) cin>>eu[i]>>ev[i];
    init_dsu(k);
    dfs_sz(1);
    dfs(1, true);

    for(int i=1; i<=n; i++) cout<<ans[i]<<"\n";
}

signed main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif
    cout<<fixed<<setprecision(7);
    int t =1;
    // cin>>t;
    while(t--) solve();
}