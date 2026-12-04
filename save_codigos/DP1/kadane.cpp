// Kadane 1D - Subarray NAO-VAZIO de soma maxima (funciona se tudo for negativo)
// Se puder escolher subarray vazio, inicialize cur = 0, best = 0
int cur = a[0], best = a[0];
for (int i = 1; i < n; i++) {
    cur = max(a[i], cur + a[i]);
    best = max(best, cur);
}

// Kadane 2D - Submatriz de soma maxima em O(R^2 * C)
int best = -INF;
for (int top = 0; top < R; top++) {
    vector<int> col(C, 0);
    for (int bot = top; bot < R; bot++) {
        for (int c = 0; c < C; c++) col[c] += grid[bot][c];
        int cur = col[0], row_best = col[0];
        for (int c = 1; c < C; c++) {
            cur = max(col[c], cur + col[c]);
            row_best = max(row_best, cur);
        }
        best = max(best, row_best);
    }
}

