#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pii pair<int,int>
#define f first
#define s second
#define vvi vector<vector<int>>
using mtuple = tuple<int, int, char>;
#define vt vector<tuple>
#define pqueue priority_queue<int, vector<int>, greater<int>>

const int bit = 0x3f;
const int nbit = 0xc0;
const int INF_mn = 0xc0c0c0c0c0c0c0c0;
const int INF_mx = 0x3f3f3f3f3f3f3f3f;
const int MAXN = 1e5+4;
int xi[MAXN];
int v[MAXN];
int l[MAXN];
int r[MAXN];
bool dd[MAXN];
bool f(pii& a, pii& b){
    int x1 = xi[a.s]-xi[a.f];
    int y1 = v[a.f]-v[a.s];
    int x2 = xi[b.s]-xi[b.f];
    int y2 = v[b.f]-v[b.s];
    return (x1*y2)>(x2*y1); // menor tempo no topo da pqueue
}

void solve(){  
    int n; cin>>n;
    for(int i=0; i<n; i++){
        cin>>xi[i]>>v[i];
        l[i] = i-1;
        r[i] = i+1;
    }
    priority_queue<pii, vector<pii>, decltype(&f)> pq(f);
    // colocando as colisões entre vizinhos
    for(int i=0; i<n-1; i++){
        // se o anterior tiver uma velocidade menor, nunca haverá colisão
        if(v[i]>v[i+1]){ 
            pq.push({i, i+1});
        } 
    }
    while(!pq.empty()){
        auto [u,w] = pq.top(); pq.pop();
        // se já caiu, só ignora
        if(dd[u]||dd[w]) continue;
        dd[u]=1; dd[w]=1;
        // atualizando os vizinhos
        int i= l[u];
        int j = r[w];
        if(i>=0) r[i] = j;
        if(j<n) l[j] = i;
        // se o vizinho da esquerda é mais veloz, então pode ter colisão
        if(i>=0&&j<n&&v[i]>v[j]) pq.push({i,j});
    }
    vector<int> ans;
    for(int i=0; i<n; i++){
        if(!dd[i]) ans.push_back(i+1);
    }
    cout<<(int)ans.size()<<"\n";
    for(auto o:ans) cout<<o<<" ";
    cout<<"\n";
}


signed main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif
    int t=1;
    // cin>>t;
    while(t--) solve();
    return 0;
}