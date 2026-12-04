#include <bits/stdc++.h>
#define int long long
const int MOD = 1e9 + 7;
const int INF = 0x3f3f3f3f3f3f3f3f;

// A) Contar subsets com soma exata K (0/1, mod 1e9+7)
// Obs: trata a[i] == 0 corretamente sem precisar de caso especial
vector<int> dp(K + 1, 0);
dp[0] = 1;
for (int x : a) {
    for (int s = K; s >= x; s--) { // trocar para (s = x; s <= K; s++) se puder repetir
        dp[s] += dp[s - x];
        if (dp[s] >= MOD) dp[s] -= MOD; // mais rapido que % MOD
    }
}
// resposta: dp[K]



// B) Mochila 0/1 - MAXIMO valor com peso ate W
vector<int> dp(W + 1, 0);
for (int i = 0; i < n; i++) {
    for (int w = W; w >= peso[i]; w--) {
        dp[w] = max(dp[w], dp[w - peso[i]] + val[i]);
    }
}
// resposta: dp[W]



// C) Mochila 0/1 - MINIMO custo para atingir PELO MENOS X (ex: Four is too much)
vector<int> dp(X + 1, INF);
dp[0] = 0;
for (int i = 0; i < n; i++) {
    for (int w = X; w >= 0; w--) {
        if (dp[w] == INF) continue;
        int nw = min(X, w + peso[i]); // para soma EXATA: trocar por if (w + peso[i] <= X)
        dp[nw] = min(dp[nw], dp[w] + custo[i]);
    }
}
// resposta: (dp[X] < INF ? dp[X] : -1)



// D) Recuperação
vector<int> dp(W + 1, 0);
vector<vector<bool>> take(n, vector<bool>(W + 1, false));
for (int i = 0; i < n; i++) {
    for (int w = W; w >= peso[i]; w--) {
        if (dp[w - peso[i]] + val[i] > dp[w]) {
            dp[w] = dp[w - peso[i]] + val[i];
            take[i][w] = true;
        }
    }
}

vector<int> itens;
// Se a resposta puder estar em um w menor que W (ex: soma exata),
// inicie w no indice que maximiza/minimiza dp[w].
for (int i = n - 1, w = W; i >= 0; i--) {
    if (take[i][w]) {
        itens.push_back(i); // indice 0-based do item
        w -= peso[i];
    }
}
reverse(itens.begin(), itens.end());



// E) Recuperação DP rec
int dp[MAXN][MAXW];

int rec(int i, int w) {
    if (i == n) return 0; // Min custo: trocar por if (w <= 0) return 0; if (i == n) return INF_mx;
    if (dp[i][w] != -1) return dp[i][w];

    int np = rec(i + 1, w);
    int p = -INF_mx; // Min custo: INF_mx
    if (w >= peso[i]) { // Min "pelo menos X": tirar esse if
        p = rec(i + 1, w - peso[i]) + val[i]; // Ilimitada (pode repetir): rec(i, w - peso[i])
    }
    return dp[i][w] = max(p, np); // Min custo: min(p, np)
}

vector<int> itens;
void recover(int i, int w) {
    if (i == n) return; // Min custo: if (w <= 0 || i == n) return;
    if (w >= peso[i] && rec(i, w) == rec(i + 1, w - peso[i]) + val[i]) {
        itens.push_back(i);
        recover(i + 1, w - peso[i]);
    } else {
        recover(i + 1, w);
    }
}
// Uso: memset(dp, -1, sizeof(dp)); int ans = rec(0, W); recover(0, W);