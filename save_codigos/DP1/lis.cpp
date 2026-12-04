#include <bits/stdc++.h>
vector<int> lis;
for (int x : a) {
    // lower_bound: estritamente crescente (1, 2, 3)
    // upper_bound: nao-decrescente (1, 2, 2, 3)
    auto it = lower_bound(lis.begin(), lis.end(), x);
    if (it == lis.end()) lis.push_back(x);
    else *it = x;
}

// tamanho da LIS: lis.size()
vector<int> get_lis(const vector<int>& a) {
    int n = a.size();
    if (n == 0) return {};
    vector<int> tails, tail_idx, parent(n, -1);

    for (int i = 0; i < n; i++) {
        // lower_bound: estritamente crescente | upper_bound: nao-decrescente
        int pos = lower_bound(tails.begin(), tails.end(), a[i]) - tails.begin();
        if (pos == (int)tails.size()) {
            tails.push_back(a[i]);
            tail_idx.push_back(i);
        } else {
            tails[pos] = a[i];
            tail_idx[pos] = i;
        }
        if (pos > 0) parent[i] = tail_idx[pos - 1];
    }

    vector<int> ans;
    for (int cur = tail_idx.back(); cur != -1; cur = parent[cur]) {
        ans.push_back(a[cur]); // troque por cur se quiser os indices
    }
    reverse(ans.begin(), ans.end());
    return ans;
}