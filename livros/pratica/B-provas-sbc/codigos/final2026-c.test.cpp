// Contra a DP direta na grade, com a contagem de cada movimento.
#include "scripts/teste_solucao.hpp"
#include "final2026-c.cpp"
#undef main

int main() {
    assert(roda("3 3 1 1") == "280\n" && roda("2 163 2 0") == "20719340\n");
    for (int r = 2; r <= 4; r++)
        for (int c = 2; c <= 4; c++)
            for (int u = 0; u <= 3; u++)
                for (int l = 0; l <= 3; l++) {
                    map<array<int, 4>, ll> f = {{{1, 1, 0, 0}, 1}};
                    for (int p = 0; p < r + c - 2 + 2 * (u + l); p++) {
                        map<array<int, 4>, ll> g;
                        for (auto [e, q] : f) {
                            auto [i, j, a, b] = e;
                            if (i < r) g[{i + 1, j, a, b}] += q;
                            if (j < c) g[{i, j + 1, a, b}] += q;
                            if (i > 1 && a < u) g[{i - 1, j, a + 1, b}] += q;
                            if (j > 1 && b < l) g[{i, j - 1, a, b + 1}] += q;
                        }
                        f = g;
                    }
                    string e = to_string(r) + " " + to_string(c) + " " +
                               to_string(u) + " " + to_string(l);
                    ll q = f[{r, c, u, l}] % 998244353;
                    assert(roda(e) == to_string(q) + "\n");
                }
}
