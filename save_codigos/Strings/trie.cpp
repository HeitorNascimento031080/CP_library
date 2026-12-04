// Trie (strings) + Trie2 (binaria / XOR)
// ALF = 26 se so minusculas (~50% menos RAM). LOG = 30 (1e9) ou 60 (1e18).
const int ALF = 52;
const int LOG = 30;

struct Node {
    signed nxt[ALF] {};
    signed subtree_cont = 0, end_cont = 0;
};

int to_id(char ch) {
    if (ch >= 'a' && ch <= 'z') return ch - 'a';
    return (ch - 'A') + 26;
}

struct Trie {
    vector<Node> tr;
    Trie() : tr(1) {}

    void add_w(const string& str) {
        int cur = 0;
        for (char ch : str) {
            int id = to_id(ch);
            if (!tr[cur].nxt[id]) { tr[cur].nxt[id] = tr.size(); tr.emplace_back(); }
            tr[cur].subtree_cont++;
            cur = tr[cur].nxt[id];
        }
        tr[cur].subtree_cont++; tr[cur].end_cont++;
    }

    int qy_prefix(const string& str) {
        int cur = 0;
        for (char ch : str) {
            if (!tr[cur].nxt[to_id(ch)]) return 0;
            cur = tr[cur].nxt[to_id(ch)];
        }
        return tr[cur].subtree_cont;
    }

    int cont_w(const string& str) {
        int cur = 0;
        for (char ch : str) {
            if (!tr[cur].nxt[to_id(ch)]) return 0;
            cur = tr[cur].nxt[to_id(ch)];
        }
        return tr[cur].end_cont;
    }

    void erase_w(const string& str) {
        if (cont_w(str) == 0) return;
        int cur = 0;
        for (char ch : str) {
            tr[cur].subtree_cont--;
            cur = tr[cur].nxt[to_id(ch)];
        }
        tr[cur].subtree_cont--; tr[cur].end_cont--;
    }
};

struct Node2 {
    signed nxt[2] {};
    signed cont = 0;
};

struct Trie2 {
    vector<Node2> tr;
    Trie2() : tr(1) {}

    void add_num(int num) {
        int cur = 0;
        for (int b = LOG; b >= 0; b--) {
            int id = (num >> b) & 1;
            if (!tr[cur].nxt[id]) { tr[cur].nxt[id] = tr.size(); tr.emplace_back(); }
            tr[cur].cont++;
            cur = tr[cur].nxt[id];
        }
        tr[cur].cont++;
    }

    void erase_num(int num) { // garantir que num existe na trie
        int cur = 0;
        for (int b = LOG; b >= 0; b--) {
            int id = (num >> b) & 1;
            if (tr[cur].cont > 0) tr[cur].cont--;
            cur = tr[cur].nxt[id];
        }
        if (tr[cur].cont > 0) tr[cur].cont--;
    }

    // LEMBRETE: p/ subarray (prefix xor) ou multiset com 0, dar T.add_num(0) antes!
    int max_xor(int num) {
        int cur = 0, ans = 0;
        for (int b = LOG; b >= 0; b--) {
            int id = (num >> b) & 1;
            int nxt_d = tr[cur].nxt[!id];
            if (nxt_d && tr[nxt_d].cont > 0) { ans |= (1LL << b); cur = nxt_d; }
            else cur = tr[cur].nxt[id];
        }
        return ans;
    }

    int min_xor(int num) {
        int cur = 0, ans = 0;
        for (int b = LOG; b >= 0; b--) {
            int id = (num >> b) & 1;
            int nxt_s = tr[cur].nxt[id];
            if (nxt_s && tr[nxt_s].cont > 0) cur = nxt_s;
            else { ans |= (1LL << b); cur = tr[cur].nxt[!id]; }
        }
        return ans;
    }

    // Quantos y na trie tem (num ^ y) < k (p/ <= k, chamar com k + 1)
    int count_less_xor(int num, int k) {
        if (k <= 0) return 0;
        if (k >= (1LL << (LOG + 1))) return tr[0].cont;
        int cur = 0, ans = 0;
        for (int b = LOG; b >= 0; b--) {
            int id = (num >> b) & 1, kb = (k >> b) & 1;
            if (kb) {
                int nxt_s = tr[cur].nxt[id];
                if (nxt_s) ans += tr[nxt_s].cont; // xor da 0 aqui (< 1), conta toda subarvore
                cur = tr[cur].nxt[!id];
            } else {
                cur = tr[cur].nxt[id]; // xor precisa dar 0 aqui
            }
            if (!cur || tr[cur].cont == 0) break;
        }
        return ans;
    }
};