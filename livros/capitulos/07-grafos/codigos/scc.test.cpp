#include "2sat.cpp"
int main() {
    mt19937 rng(211);
    for (int t = 0; t < 400; t++) {
        int n = 1 + rng() % 9, m = rng() % 20;
        vector<vi> adj(n);
        vector<vector<bool>> r(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) r[i][i] = true;
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            adj[u].push_back(v), r[u][v] = true;
        }
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (r[i][k] && r[k][j]) r[i][j] = true;
        SCC s(adj);
        auto [kc, nk] = kosaraju(adj);
        assert(s.ncomp == nk);
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
            bool mesma = r[u][v] && r[v][u];
            assert((s.comp[u] == s.comp[v]) == mesma && (kc[u] == kc[v]) == mesma);
            // ordens: Tarjan inversa, Kosaraju topológica
            if (u != v && adj[u].end() != find(all(adj[u]), v) && !mesma)
                assert(s.comp[u] > s.comp[v] && kc[u] < kc[v]);
        }
        auto dag = s.condensacao();
        for (int c = 0; c < s.ncomp; c++) for (int d : dag[c]) assert(c > d);
    }
    // 2-SAT contra força bruta
    for (int t = 0; t < 400; t++) {
        int n = 1 + rng() % 7, m = rng() % 14;
        TwoSat ts(n);
        vector<pii> cl;
        for (int i = 0; i < m; i++) {
            int a = TwoSat::lit(rng() % n, rng() % 2), b = TwoSat::lit(rng() % n, rng() % 2);
            int tipo = rng() % 4;
            if (tipo == 0) ts.ou(a, b), cl.push_back({a, b});
            else if (tipo == 1) ts.xou(a, b), cl.push_back({a, b}), cl.push_back({a ^ 1, b ^ 1});
            else if (tipo == 2) ts.forca(a), cl.push_back({a, a});
            else ts.igual(a, b), cl.push_back({a ^ 1, b}), cl.push_back({b ^ 1, a});
        }
        auto vale = [&](int l, int mask) { return (bool)(mask >> (l / 2) & 1) == !(l & 1); };
        bool existe = false;
        for (int mask = 0; mask < (1 << n) && !existe; mask++) {
            bool ok = true;
            for (auto [a, b] : cl) if (!vale(a, mask) && !vale(b, mask)) ok = false;
            existe = ok;
        }
        assert(ts.resolve() == existe);
        if (existe) {
            int mask = 0;
            for (int x = 0; x < n; x++) if (ts.valor[x]) mask |= 1 << x;
            for (auto [a, b] : cl) assert(vale(a, mask) || vale(b, mask));
        }
    }
}
