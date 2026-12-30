// Contra todos os caminhos simples de P a cada destino.
#include "scripts/teste_solucao.hpp"
#include "final2023-m.cpp"
#undef main

int main() {
    mt19937 rng(1);
    int com = 0;
    for (int rep = 0; rep < 3000; rep++) {
        int n = rng() % 5 + 2, p = rng() % n, g = rng() % n;
        if (p == g) continue;
        vector<vi> w(n, vi(n, 0));
        auto liga = [&](int a, int b) { w[a][b] = w[b][a] = rng() % 3 + 1; };
        for (int i = 1; i < n; i++) liga(i, rng() % i);
        for (int k = rng() % 5; k > 0; k--) {
            int a = rng() % n, b = rng() % n;
            if (a != b) liga(a, b);
        }
        int m = 0;
        string e, r;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++)
                if (w[i][j])
                    m++, e += to_string(i + 1) + " " + to_string(j + 1) + " " +
                              to_string(w[i][j]) + "\n";
        for (int t = 0; t < n; t++) {
            if (t == p) continue;
            int melhor = INT_MAX;
            bool ok = false;             // vale para todos os mínimos
            function<void(int, int, int, int)> f =
                [&](int u, int vis, int d, int dg) {
                    if (u == g) dg = d;
                    if (u == t) {
                        bool bom = dg >= 0 && 2 * dg == d;
                        if (d < melhor) melhor = d, ok = bom;
                        else if (d == melhor) ok = ok && bom;
                        return;
                    }
                    for (int v = 0; v < n; v++)
                        if (w[u][v] && !(vis >> v & 1))
                            f(v, vis | 1 << v, d + w[u][v], dg);
                };
            f(p, 1 << p, 0, -1);
            if (ok) r += (r.empty() ? "" : " ") + to_string(t + 1);
        }
        com += !r.empty();
        assert(roda(to_string(n) + " " + to_string(m) + "\n" +
                    to_string(p + 1) + " " + to_string(g + 1) + "\n" + e) ==
               (r.empty() ? "*" : r) + "\n");
    }
    assert(com > 100);
}
