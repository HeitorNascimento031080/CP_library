#include <bits/stdc++.h>
using namespace std;
#define int long long

// Double String Hashing - O(N) build, O(1) query (retorna int 64-bit)
// Chamar init_hash() UMA VEZ no main!
const int MAXN = 1e6 + 5;
const int M1 = 1e9 + 7, M2 = 1e9 + 9;
int P, pw1[MAXN], pw2[MAXN];

void init_hash() {
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    P = uniform_int_distribution<int>(3e2, 1e8)(rng);
    pw1[0] = pw2[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        pw1[i] = pw1[i - 1] * P % M1;
        pw2[i] = pw2[i - 1] * P % M2;
    }
}

struct Hash {
    vector<int> h1, h2;
    Hash() {}
    Hash(const string& s) { // se for vector<int>, trocar tipo (somar +1 se tiver 0)
        int n = s.size();
        h1.assign(n + 1, 0); h2.assign(n + 1, 0);
        for (int i = 0; i < n; i++) {
            h1[i + 1] = (h1[i] * P + s[i]) % M1;
            h2[i + 1] = (h2[i] * P + s[i]) % M2;
        }
    }
    int get(int l, int r) { // 0-indexed, inclusivo [l, r]
        int len = r - l + 1;
        int a = (h1[r + 1] - h1[l] * pw1[len] % M1 + M1) % M1;
        int b = (h2[r + 1] - h2[l] * pw2[len] % M2 + M2) % M2;
        return (a << 32) | b;
    }
};

// Opcional: hash de (sub1 + sub2) sabendo o tamanho de sub2
int concat_hash(int a, int b, int len_b) {
    int x = ((a >> 32) * pw1[len_b] + (b >> 32)) % M1;
    int y = ((a & 0xffffffffLL) * pw2[len_b] + (b & 0xffffffffLL)) % M2;
    return (x << 32) | y;
}

/* === RECEITAS RAPIDAS ===
// 1) Palindromo em O(1):
string rs(s.rbegin(), s.rend());
Hash h(s), rh(rs);
auto is_pal = [&](int l, int r) {
    return h.get(l, r) == rh.get(n - 1 - r, n - 1 - l);
};

// 2) LCP de s[i..] e t[j..] em O(log N):
int lo = 0, hi = min((int)s.size() - i, (int)t.size() - j);
while (lo < hi) {
    int mid = (lo + hi + 1) / 2;
    if (hs.get(i, i + mid - 1) == ht.get(j, j + mid - 1)) lo = mid;
    else hi = mid - 1;
} // lo = tamanho do maior prefixo comum
*/