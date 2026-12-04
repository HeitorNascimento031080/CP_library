#include <bits/stdc++.h>
using namespace std;

#define int long long
const int MAXN  =2e5+4;
int a[MAXN];

struct Node{
    int ans; 
};

const Node NEUTRAL = {0};
Node seg[4*MAXN];

Node mk_node(int x){
    return {x};
}

Node uni(Node a, Node b){
    // Node ret;
    // ret.tam = a.tam+b.tam;
    // // 000|01 == 0000|1
    // if(a.tam==a.pref) ret.pref = a.pref+b.pref;
    // else ret.pref = a.pref;
    // if(b.tam==b.suf) ret.suf = b.suf+a.suf;
    // else ret.suf = b.suf;
    // ret.ans = a.ans+b.ans+((a.tam*b.tam)-(a.suf*b.pref)); 
    return {a.ans+b.ans};
}

Node build(int p, int l, int r){
    if(l==r) return seg[p] = {a[l]};
    int mid = (l+r)/2;
    return seg[p] = uni(build(2*p+1, l, mid),build(2*p+2, mid+1, r));
}

Node qy(int i, int j, int p, int l, int r){
    if(l>j||r<i) return NEUTRAL;
    if(l>=i&&r<=j) return seg[p];
    int mid = (l+r)/2;
    return uni(qy(i,j,2*p+1, l, mid),qy(i,j,2*p+2, mid+1, r));
}

Node upd(int i, int x, int p, int l, int r){
    if(l>i||r<i) return seg[p];
    if(l==r) return seg[p] = {x};
    int mid = (l+r)/2;
    return seg[p] = uni(upd(i,x,2*p+1, l, mid),upd(i,x,2*p+2, mid+1, r));
}

signed main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif
    int t =1;
    // cin>>t;
    while(t--) solve();
}