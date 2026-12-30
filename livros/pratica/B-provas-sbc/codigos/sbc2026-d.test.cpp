// Contra as fórmulas das 8 simetrias.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-d.cpp"
#undef main

int main() {
    assert(roda("3 3\n.#.\n...\n#.#\n") == "2\n");
    assert(roda("2 4\n....\n....\n") == "4\n");
    assert(roda("1 1\n#\n") == "8\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 3000; rep++) {
        int n = al(1, 4), m = rep % 2 ? n : al(1, 4), r = 0;
        vector<string> g(n, string(m, '.'));
        for (int t = al(0, 3); t--;) g[al(0, n - 1)][al(0, m - 1)] = '#';
        for (int s = 0; s < 8; s++) {
            if ((s & 4) && n != m) continue;       // s & 4: transpõe
            bool ok = true;
            for (int i = 0; i < n; i++)
                for (int j = 0; j < m; j++) {
                    int a = s & 1 ? n - 1 - i : i, b = s & 2 ? m - 1 - j : j;
                    if (s & 4) swap(a, b);
                    ok &= g[i][j] == '#' || g[a][b] == '.';
                }
            r += ok;
        }
        string e = to_string(n) + " " + to_string(m) + "\n";
        for (auto& l : g) e += l + "\n";
        assert(roda(e) == to_string(r) + "\n");
    }
}
