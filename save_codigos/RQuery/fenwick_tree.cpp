// Fenwick Tree (BIT) - O(log N) por op, 1-indexed
const int MAXN = 2e5 + 5;
int bit[MAXN], n;

void add(int i, int val) { // NUNCA passar i = 0 (da TLE!)
    for (; i <= n; i += i & -i) bit[i] += val;
}

int sum(int i) {
    int res = 0;
    for (; i > 0; i -= i & -i) res += bit[i];
    return res;
}

int query(int l, int r) { return sum(r) - sum(l - 1); }

// Menor i tq sum(i) >= k (requer valores >= 0). Retorna n+1 se sum(n) < k
int kth(int k) {
    int idx = 0;
    for (int p = 1LL << 20; p > 0; p >>= 1) { // 1<<20 > 1e6
        if (idx + p <= n && bit[idx + p] < k) {
            idx += p;
            k -= bit[idx];
        }
    }
    return idx + 1;
}

/* === EXEMPLOS RAPIDOS DE USO ===
// 1) Update de ponto (a[pos] = novo) + soma em [l, r]:
for (int i = 1; i <= n; i++) { cin >> a[i]; add(i, a[i]); }
add(pos, novo - a[pos]); a[pos] = novo; // BIT soma delta, nao sobrescreve
int ans = query(l, r);

// 2) Somar +v no intervalo [l, r] + consulta em 1 ponto i (Difference Array):
add(l, v); add(r + 1, -v);
int val_i = sum(i);

// 3) Contar inversoes (com 1 <= a[i] <= n; se tiver 0, usar a[i] + 1):
int inv = 0;
for (int i = n; i >= 1; i--) { inv += sum(a[i] - 1); add(a[i], 1); }

// 4) Reset entre casos de teste:
fill(bit, bit + n + 1, 0);
*/