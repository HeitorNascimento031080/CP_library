int dp[MAXN][MAXK];

int rec(int i, int k) {
    if (k < 0) return 0;
    if (i == n) return (k == 0); // trata a[i] == 0 sem pular subconjuntos
    if (dp[i][k] != -1) return dp[i][k];

    // Contagem mod 1e9+7:
    int ans = rec(i + 1, k) + rec(i + 1, k - a[i]);
    if (ans >= MOD) ans -= MOD;
    // Se for so EXISTENCIA (0/1) ou quiser recuperar um subset, troque as 2 linhas acima por:
    // int ans = (rec(i + 1, k) | rec(i + 1, k - a[i]));
    return dp[i][k] = ans;
}

vector<int> sub;
void recover(int i, int k) { // chamar so se rec(0, K) == 1 (versao existencia)
    if (i == n) return;
    if (k >= a[i] && rec(i + 1, k - a[i])) {
        sub.push_back(i); // troque por a[i] se quiser os valores
        recover(i + 1, k - a[i]);
    } else {
        recover(i + 1, k);
    }
}
// Uso: memset(dp, -1, sizeof(dp)); int ans = rec(0, K);