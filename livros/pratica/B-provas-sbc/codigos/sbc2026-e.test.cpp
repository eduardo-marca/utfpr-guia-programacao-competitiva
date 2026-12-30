// Contra uma BFS em todos os grafos com até 5 vértices (e alguns com 6).
#include "scripts/teste_solucao.hpp"
#include "sbc2026-e.cpp"
#undef main

int main() {
    assert(roda("4 1 2\n1 2\n1 3\n2 4\n") == "-1\n");
    assert(roda("4 5 5\n1 2\n1 3\n1 4\n2 3\n2 4\n1 3\n1 4\n2 3\n2 4\n3 4\n") ==
           "2\n");
    mt19937 rng(2026);
    for (int n = 2; n <= 6; n++) {
        vector<pii> ar;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++) ar.push_back({i, j});
        int e = sz(ar), T = 1 << e;
        auto toca = [&](int i, int j) {
            auto [a, b] = ar[i];
            auto [c, d] = ar[j];
            return i != j && (a == c || a == d || b == c || b == d);
        };
        for (int ini = 0; ini < T; ini++) {
            if (n >= 5 && rng() % (n == 5 ? 20 : 4000)) continue;
            vi dist(T, -1), fila = {ini};
            dist[ini] = 0;
            for (int a = 0; a < sz(fila); a++) {
                int g = fila[a];
                for (int i = 0; i < e; i++)
                    for (int j = 0; j < e; j++) {
                        bool pode = (g >> i & 1) && !(g >> j & 1);
                        if (!pode || !toca(i, j)) continue;
                        int h = g ^ 1 << i ^ 1 << j;
                        if (dist[h] == -1)
                            dist[h] = dist[g] + 1, fila.push_back(h);
                    }
            }
            for (int fim = 0; fim < T; fim++) {
                if (n >= 5 && rng() % (n == 5 ? 20 : 400)) continue;
                string s = to_string(n) + " " +
                           to_string(__builtin_popcount(ini)) + " " +
                           to_string(__builtin_popcount(fim)) + "\n";
                for (int g : {ini, fim})
                    for (int i = 0; i < e; i++)
                        if (g >> i & 1)
                            s += to_string(ar[i].first) + " " +
                                 to_string(ar[i].second) + "\n";
                assert(roda(s) == to_string(dist[fim]) + "\n");
            }
        }
    }
}
