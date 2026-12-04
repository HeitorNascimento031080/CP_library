
// A) Minimax Simétrico — Negamax
int dp[MAXN][MAXN];
bool vis[MAXN][MAXN]; // OBRIGATORIO: diferenca pode ser negativa, nao usar -1

// Retorna: (pontos de quem joga agora) - (pontos do outro)
int rec(int l, int r) {
    if (l > r) return 0;
    if (vis[l][r]) return dp[l][r];
    vis[l][r] = true;

    // Minha jogada: ganho o elemento e SUBTRAIO o melhor que o oponente consegue depois
    int esq = a[l] - rec(l + 1, r);
    int dir = a[r] - rec(l, r - 1);
    return dp[l][r] = max(esq, dir);
}
// Uso:
// memset(vis, false, sizeof(vis));
// int diff = rec(0, n - 1);              // P1 - P2
// int p1 = (soma_total + diff) / 2;      // pontuacao absoluta do Jogador 1
// int p2 = (soma_total - diff) / 2;      // pontuacao absoluta do Jogador 2


// B) Minimax Explícito com turn
int dp[MAXN][MAXN][2];
bool vis[MAXN][MAXN][2];

// turn = 0 (MAX, Jogador 1) | turn = 1 (MIN, Jogador 2)
int rec(int l, int r, int turn) {
    if (l > r) return 0;
    if (vis[l][r][turn]) return dp[l][r][turn];
    vis[l][r][turn] = true;

    if (turn == 0) { // Jogador 1 maximiza (ex: soma pontos dele)
        int op1 = a[l] + rec(l + 1, r, 1);
        int op2 = a[r] + rec(l, r - 1, 1);
        return dp[l][r][turn] = max(op1, op2);
    } else {         // Jogador 2 minimiza o placar do Jogador 1 (ou subtrai a[l]/a[r] se for diferenca)
        int op1 = rec(l + 1, r, 0);
        int op2 = rec(l, r - 1, 0);
        return dp[l][r][turn] = min(op1, op2);
    }
}

// C) DP de Jogo Ganha / Perde (0 ou 1)
int dp[MAXK]; // inicializar com memset(dp, -1, sizeof(dp))
// Retorna 1 se quem joga agora GANHA, 0 se PERDE
int win(int k) {
    if (dp[k] != -1) return dp[k];

    for (int mv : moves) {
        if (k >= mv && !win(k - mv)) { // achou uma jogada que faz o oponente perder
            return dp[k] = 1;
        }
    }
    return dp[k] = 0; // toda jogada valida entrega vitoria pro oponente (ou nao ha jogadas)
}
// Uso: cout << (win(K) ? "First" : "Second") << "\n";