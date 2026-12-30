#include "euler.cpp"
int main() {
    mt19937 rng(227);
    for (int t = 0; t < 1500; t++) {
        int n = 1 + rng() % 5, m = rng() % 8, s = rng() % n;
        bool dir = rng() % 2;
        vector<pii> es(m);
        for (auto& [u, v] : es) u = rng() % n, v = rng() % n;
        // força bruta: backtracking sobre as arestas
        vector<bool> usada(m, false);
        function<bool(int, int)> bt = [&](int u, int k) -> bool {
            if (k == m) return true;
            for (int i = 0; i < m; i++) if (!usada[i]) {
                auto [a, b] = es[i];
                int v = -1;
                if (a == u) v = b;
                else if (!dir && b == u) v = a;
                if (v == -1) continue;
                usada[i] = true;
                bool r = bt(v, k + 1);
                usada[i] = false;
                if (r) return true;
            }
            return false;
        };
        bool existe = bt(s, 0);
        vi c = dir ? euler_dirigido(n, es, s) : euler_nao_dirigido(n, es, s);
        assert(!c.empty() == existe);
        if (!existe) continue;
        assert(sz(c) == m + 1 && c[0] == s);
        // confere que usa cada aresta uma vez
        multiset<pii> resto;
        for (auto [u, v] : es) resto.insert(dir ? pii{u, v} : pii{min(u, v), max(u, v)});
        for (int i = 0; i < m; i++) {
            pii e = dir ? pii{c[i], c[i + 1]} : pii{min(c[i], c[i + 1]), max(c[i], c[i + 1])};
            auto it = resto.find(e);
            assert(it != resto.end());
            resto.erase(it);
        }
    }
}
