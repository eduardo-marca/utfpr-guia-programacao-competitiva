// Contra a simulação do torneio com n = 1, 2, 3...
#include "scripts/teste_solucao.hpp"
#include "sbc2025-k.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62882);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 49; rep++) {
        int a = rep / 7 + 1, b = rep % 7 + 1, n = 1;
        for (;; n++) {
            vector<vi> g(a + 1, vi(b + 1, 0));
            g[0][0] = n;
            bool ok = true;
            for (int w = 0; w < a; w++)
                for (int l = 0; l < b; l++) {
                    ok &= g[w][l] % 2 == 0;
                    g[w + 1][l] += g[w][l] / 2, g[w][l + 1] += g[w][l] / 2;
                }
            if (ok) break;
        }
        assert(roda(lin(vi{a, b})) == to_string(n) + "\n");
    }
}
