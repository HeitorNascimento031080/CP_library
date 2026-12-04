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
const int MAXN = 2e5+4;
int camp[9];
bool can[9][9];
int dp[MAXN];
vvi cond = {{0, 1, 2}, {3,4,5}, {6,7,8}, {0,3,6}, {1,4,7}, {2,5,8}, {0,4,8}, {2,4,6}};

bool vy(int p){
    for(int i=0; i<8; i++){
        if(camp[cond[i][0]]==p&&
            camp[cond[i][1]]==p&&
            camp[cond[i][2]]==p) return true;
    }
    return false;
}

bool ok(int a){
    if(camp[a]) return false;
    for(int i=0; i<9; i++){
        if(can[i][a]&&!camp[i]) return false;
    } 
    return true;
}

int hashs(int num){
    int h = 0;
    for(int i=0; i<9; i++) h = h*3+camp[i];
    return h;
}

int rec(int jo){
    if(vy(1)) return 1;
    if(vy(2)) return -1;
    int id  = hashs(jo);
    if(dp[id]!=-2) return dp[id];
    bool c = false;
    // vez X
    if(jo==1){
        int op = -100;
        for(int i=0; i<9; i++){
            if(ok(i)){
                c= true;
                camp[i] = 1;
                op = max(op, rec(2));
                camp[i]=0;
            }
        }
        return dp[id] = c?op:0;
    }
    // vez O
    else{
        int op = 100;
        for(int i=0; i<9; i++){
            if(ok(i)){
                c= true;
                camp[i] = 2;
                op = min(op, rec(1));
                camp[i]=0;
            }
        }
        return dp[id] = c?op:0;

    }
}

void ini(){
    for(int i=0; i<MAXN; i++) dp[i]=-2;
}

signed main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif
    ini();
    int t=1;
    // cin>>t;
    while(t--) solve();
    return 0;
}