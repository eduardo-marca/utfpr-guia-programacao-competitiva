#include "subarvore-isomorfa.cpp"
int main() {
    mt19937 rng(27);
    auto arvore = [&](int n) {
        vector<vi> a(n);
        int tipo = rng() % 3;
        for (int v = 1; v < n; v++) {
            int q = tipo == 0 ? rng() % v : tipo == 1 ? max(0, v - 1 - (int)(rng() % 2)) : rng() % min(v, 2);
            a[v].push_back(q), a[q].push_back(v);
        }
        return a;
    };
    // força bruta: injeção que leva arestas de P em arestas de G
    int sim = 0, nao = 0;
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 8 + 1, m = rng() % min(n + 1, 6) + 1;
        auto g = arvore(n), p = arvore(m);
        vi img(m, -1);
        vector<bool> usado(n);
        function<bool(int)> tenta = [&](int v) {
            if (v == m) return true;
            for (int u = 0; u < n; u++) {
                if (usado[u]) continue;
                bool ok = true;
                for (int w : p[v]) if (w < v && !count(all(g[u]), img[w])) ok = false;
                if (!ok) continue;
                usado[u] = true, img[v] = u;
                if (tenta(v + 1)) return true;
                usado[u] = false;
            }
            return false;
        };
        bool r = tenta(0);
        assert(SubarvoreIsomorfa(g, p).existe() == r);
        (r ? sim : nao)++;
    }
    assert(sim > 300 && nao > 300);
}
