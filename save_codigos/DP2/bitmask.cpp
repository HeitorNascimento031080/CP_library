#include <bits/stdc++.h>
#define int long long
using namespace std;

// 1) Builtins O(1) para 64 bits (sempre sufixo 'll' com #define int long long)
// ATENCAO: ctzll(0) e clzll(0) sao Undefined Behavior (UB)!
int popcnt(int x) { return __builtin_popcountll(x); }       // qtd de bits 1
int lsb_idx(int x) { return __builtin_ctzll(x); }           // indice do menor bit 1 (x > 0)
int msb_idx(int x) { return 63 - __builtin_clzll(x); }      // indice do maior bit 1 = floor(log2(x)) (x > 0)
// lsb_val = (x & -x)  |  apaga lsb: x &= (x - 1)  |  bit b: (x >> b) & 1  |  usar sempre (1LL << b)

// 2) Iterar apenas sobre os bits ligados de mask | O(popcount)
void iterate_bits(int mask) {
    for (int m = mask; m; m &= m - 1) {
        int b = __builtin_ctzll(m);
        // usa bit b
    }
}

// 3) Iterar sobre todas as submascaras nao-vazias de mask
// Fazendo para toda mask em [0, 2^N - 1], custo total = O(3^N)
void iterate_submasks(int mask) {
    for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
        // transicao usando sub e (mask ^ sub)
    }
}

// 4) SOS DP (Sum Over Subsets) | O(N * 2^N)
// Entrada: F[mask] = A[mask]. Saida: F[mask] = soma de A[sub] para todo subconjunto sub de mask
void sos_subsets(vector<int>& F, int N) {
    for (int i = 0; i < N; i++)
        for (int mask = 0; mask < (1LL << N); mask++)
            if (mask & (1LL << i))
                F[mask] += F[mask ^ (1LL << i)];
}
// Para soma sobre SUPERCONJUNTOS (sup & mask == mask):
// troque o if por: if (!(mask & (1LL << i))) F[mask] += F[mask | (1LL << i)];

// 5) Padrao Bit-by-Bit (ex: maximizar sum(a[k] ^ a[i]) — CF 2094E Boneca Ambalabu) | O(30 * N)
int max_xor_sum(const vector<int>& a) {
    int n = a.size(), cnt[31] = {};
    for (int x : a)
        for (int b = 0; b < 30; b++)
            if ((x >> b) & 1) cnt[b]++;

    int best = 0;
    for (int x : a) {
        int cur = 0;
        for (int b = 0; b < 30; b++) {
            int diff = ((x >> b) & 1) ? (n - cnt[b]) : cnt[b];
            cur += diff * (1LL << b);
        }
        best = max(best, cur);
    }
    return best;
}