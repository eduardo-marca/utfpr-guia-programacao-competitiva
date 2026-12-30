// Trie (árvore de prefixos) de strings minúsculas. O(|s|) por operação.
// Nó 0 é a raiz. passa[v]: palavras com o prefixo de v; fim[v]: palavras
// que terminam em v.
struct Trie {
    vector<array<int, 26>> nxt;
    vi passa, fim;
    Trie() { novo(); }
    int novo() {
        nxt.push_back({}), nxt.back().fill(-1);
        passa.push_back(0), fim.push_back(0);
        return sz(nxt) - 1;
    }
    void insere(const string& s) {
        int v = 0;
        passa[v]++;
        for (char ch : s) {
            int c = ch - 'a';
            if (nxt[v][c] == -1) {
                int u = novo();                 // novo() pode realocar nxt
                nxt[v][c] = u;
            }
            v = nxt[v][c], passa[v]++;
        }
        fim[v]++;
    }
    int no(const string& s) {                   // nó do prefixo s, ou -1
        int v = 0;
        for (char ch : s)
            if ((v = nxt[v][ch - 'a']) == -1) return -1;
        return v;
    }
    int conta(const string& s) {
        int v = no(s);
        return v == -1 ? 0 : fim[v];
    }
    int com_prefixo(const string& p) {
        int v = no(p);
        return v == -1 ? 0 : passa[v];
    }
};

// Trie binária para XOR: multiconjunto de inteiros de B bits, com
// inserção, remoção e maior x ^ y com y no conjunto. O(B) por operação.
struct TrieXor {
    static const int B = 30;
    vector<array<int, 2>> nxt = {{-1, -1}};
    vi cnt = {0};
    void add(int x, int d) {                    // d = +1 insere, -1 remove
        int v = 0;
        cnt[v] += d;
        for (int i = B - 1; i >= 0; i--) {
            int b = x >> i & 1;
            if (nxt[v][b] == -1) {
                nxt[v][b] = sz(nxt);
                nxt.push_back({-1, -1}), cnt.push_back(0);
            }
            v = nxt[v][b], cnt[v] += d;
        }
    }
    int max_xor(int x) {                        // conjunto não vazio
        int v = 0, r = 0;
        for (int i = B - 1; i >= 0; i--) {
            int b = x >> i & 1, w = nxt[v][!b];
            if (w != -1 && cnt[w] > 0) r |= 1 << i, v = w;   // bit oposto
            else v = nxt[v][b];
        }
        return r;
    }
};
