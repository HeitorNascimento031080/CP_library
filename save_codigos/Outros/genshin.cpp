#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define pii pair<int,int>
#define f first
#define s second
#define vvi vector<vector<int>>
using mtuple = tuple<int, int, char>;
#define vt vector<tuple>
#define pqueue priority_queue<int, vector<int>, greater<int>>

const int bit = 0x3f;
const int nbit = 0xc0;
// const int INF_mn = 0xc0c0c0c0c0c0c0c0;
// const int INF_mx = 0x3f3f3f3f3f3f3f3f;
const int MAXN = 400;
int id[MAXN];
int sz[MAXN];
int cor[MAXN];
int dx[]= {1,-1,0,0};
int dy[]={0,0,-1,1};
bool valid(int x, int y){
    return x>=0&&y>=0&&x<19&&y<19; 
}

int ide(int x, int y){
    return x*19+y;
}

void ini(){
    for(int i=0; i<MAXN; i++){
        id[i]=i; sz[i]=1;
    }
}
int find(int x){
    if(id[x]==x) return x;
    return id[x] = find(id[x]);
}
void uni(int x, int y){
    x = find(x); y = find(y);
    if(x==y) return;
    if(sz[x]<sz[y]) swap(x,y);
    id[y]=x; sz[x]+=sz[y];
}
int bfs(pii u, int c){
    queue<pii> q; q.push(u);
    cor[ide(u.f, u.s)] = 0;
    int red = 0;
    while(!q.empty()){
        auto [v,x] = q.front(); q.pop();
        red++;
        for(int i=0; i<4; i++){
            int ax = dx[i]+v; int ay = dy[i]+x;
            if(!valid(ax,ay)) continue;
            int id = ide(ax, ay);
            if(cor[id]==c){
                cor[id]=0;
                q.push({ax,ay});
            }
            else if(cor[id]!=0){
                sz[find(id)]++;
            }
        }
    }   
    return red;
}

void solve(){  
    int n; cin>>n;
    for(int i=0; i<n; i++){
        int a, b; cin>>a>>b;
        a--; b--;
        int c = (i&1)?2:1;
        int op = (i&1)? 1:2;
        int val = ide(a,b);
        cor[val]= c;
        id[val] = val;
        sz[val] = 0;
        for(int k=0; k<4; k++){
            int ax = a+dx[k]; int ay = b+dy[k];
            if(!valid(ax,ay)) continue;
            int val2 = ide(ax, ay);
            if(!cor[val2]) sz[val]++;
            else sz[find(val2)]--;
        }
        for(int k=0; k<4; k++){
            int ax = a+dx[k]; int ay = b+dy[k];
            if(!valid(ax,ay)) continue;
            int val2 = ide(ax, ay);
            if(cor[val2]==c) uni(val, val2);
        }
        vector<int> dd = {0,0,0};
        for(int k=0; k<4; k++){
            int ax = a+dx[k]; int ay = b+dy[k];
            if(!valid(ax,ay)) continue;
            int val2 = ide(ax, ay);
            if(cor[val2]==op&&!sz[find(val2)]) dd[op] += bfs({ax, ay}, op);
        }  
        if(!sz[find(val)]) dd[c]+=bfs({a,b},c);
        cout<<dd[1]<<" "<<dd[2]<<"\n"; 
    }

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