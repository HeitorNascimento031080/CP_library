#include <bits/stdc++.h>
#define int long long
const int MOD  = 1e9+7;

// A) Ciclo Hamiltoniano de MENOR CUSTO (TSP fechado)
int full = (1 << n);
int dp[1 << 20][20];
dp[1][0] = 0;

for (int mask = 1; mask < full; mask++) {
    if (!(mask & 1)) continue; // 0 sempre faz parte do ciclo
    for (int u = 0; u < n; u++) {
        if (dp[mask][u] == INF) continue;
        for (int v = 0; v < n; v++) {
            if (mask & (1 << v)) continue;
            if (dist[u][v] == INF) continue;
            int nmask = mask | (1 << v);
            dp[nmask][v] = min(dp[nmask][v], dp[mask][u] + dist[u][v]);
        }
    }
}

int ans = INF;
for (int u = 1; u < n; u++) { // fecha o ciclo voltando de u para 0
    if (dp[full - 1][u] < INF && dist[u][0] < INF) {
        ans = min(ans, dp[full - 1][u] + dist[u][0]);
    }
}

// B) Contar Caminhos / Ciclos Hamiltonianos (mod 1e9+7)
// Obs: para N = 20 com limite de 256MB, usar int32_t na tabela dp (~80MB)
int full = (1 << n);
int dp[1 << 20][20]; // Vou arriscar no long long mesmo
dp[1][0] = 1;

for (int mask = 1; mask < full; mask++) {
    if (!(mask & 1)) continue;
    for (int u = 0; u < n; u++) {
        if (!dp[mask][u]) continue;
        for (int v : adj[u]) {
            if (mask & (1 << v)) continue;
            int nmask = mask | (1 << v);
            dp[nmask][v] += dp[mask][u];
            if (dp[nmask][v] >= MOD) dp[nmask][v] -= MOD;
        }
    }
}

// Caminho de 0 ate n-1: resposta = dp[full - 1][n - 1]
// Ciclo voltando pra 0: soma dp[full - 1][u] para todo u com aresta u -> 0
// (em grafo NAO-direcionado com N >= 3, divide a contagem de ciclos por 2 (mult por (MOD + 1) / 2))


// C) Recuperação
// N <= 20 | dist[u][v] = custo da aresta (ou INF_mx se nao existe)
int dist[20][20];
int dp[1 << 20][20];
int full;

int rec(int mask, int u) {
    if (mask == full) return dist[u][0]; // Caminho aberto (sem voltar pro 0): return 0;
    if (dp[mask][u] != -1) return dp[mask][u];

    int ans = INF_mx;
    for (int v = 0; v < n; v++) {
        if (!(mask & (1 << v)) && dist[u][v] < INF_mx) {
            int sub = rec(mask | (1 << v), v);
            if (sub < INF_mx) ans = min(ans, dist[u][v] + sub);
        }
    }
    return dp[mask][u] = ans;
}

vector<int> path;
void recover(int mask, int u) {
    path.push_back(u);
    if (mask == full) return;
    for (int v = 0; v < n; v++) {
        if (!(mask & (1 << v)) && dist[u][v] < INF_mx) {
            int sub = rec(mask | (1 << v), v);
            if (sub < INF_mx && rec(mask, u) == dist[u][v] + sub) {
                recover(mask | (1 << v), v);
                return;
            }
        }
    }
}
// Uso:
// full = (1 << n) - 1;
// memset(dp, -1, sizeof(dp));
// int ans = rec(1, 0);
// if (ans < INF_mx) { recover(1, 0); path.push_back(0); } // volta pro 0 no ciclo


// D) Contar caminhos / Recursiva
// N <= 20 | usa int32_t na tabela pra nao dar MLE com #define int long long
vector<int> adj[20];
int32_t dp[1 << 20][20];
int full;

int rec(int mask, int u) {
    // --- ESCOLHA 1: Caminho Hamiltoniano de 0 ate n-1 (ex: CSES Hamiltonian Flights) ---
    if (u == n - 1) return (mask == full); // poda essencial pra nao tomar TLE

    // --- ESCOLHA 2: Ciclo Hamiltoniano voltando pro 0 (comente a linha de cima) ---
    // if (mask == full) {
    //     int ways = 0;
    //     for (int v : adj[u]) if (v == 0) ways++;
    //     return ways;
    // }

    if (dp[mask][u] != -1) return dp[mask][u];

    int ans = 0;
    for (int v : adj[u]) {
        if (!(mask & (1 << v))) {
            ans += rec(mask | (1 << v), v);
            if (ans >= MOD) ans -= MOD;
        }
    }
    return dp[mask][u] = ans;
}

// Uso:
// full = (1 << n) - 1;
// memset(dp, -1, sizeof(dp));
// int ans = rec(1, 0);
// Obs (Ciclo em grafo NAO-direcionado com N >= 3):
// cada ciclo e contado nos 2 sentidos -> multiplique ans pelo inverso modular de 2 ((MOD + 1) / 2).