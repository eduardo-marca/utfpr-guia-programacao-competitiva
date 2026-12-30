// Problema C: todos os conjuntos de células em 0..9 com pelo menos duas,
// para todo x, contra todas as escolhas de células extras em 0..11.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    const int U = 12;
    // precisa[s]: menor k com que dá para pintar exatamente o conjunto s.
    vector<int> precisa(1 << U, INT_MAX);
    for (int s = 0; s < 1 << U; s++) {
        if (__builtin_popcount(s) < 2) continue;
        precisa[s] = 0;
        for (int i = 0; i < U; i++) {
            if (!(s >> i & 1)) continue;
            int perto = INT_MAX;
            for (int j = 0; j < U; j++)
                if (j != i && (s >> j & 1)) perto = min(perto, abs(i - j));
            precisa[s] = max(precisa[s], perto);
        }
    }
    for (int a = 0; a < 1 << 10; a++) {
        int n = __builtin_popcount(a);
        if (n < 2) continue;
        vector<int> melhor(U + 1, INT_MAX);
        int livres = ((1 << U) - 1) & ~a;
        for (int y = livres;; y = (y - 1) & livres) {
            int& m = melhor[__builtin_popcount(y)];
            m = min(m, precisa[a | y]);
            if (y == 0) break;
        }
        string v;
        for (int i = 0; i < 10; i++)
            if (a >> i & 1) v += to_string(i) + " ";
        for (int x = 0; x <= n; x++) {
            if (x > 0) melhor[x] = min(melhor[x], melhor[x - 1]);
            assert(roda("1\n" + to_string(n) + " " + to_string(x) + "\n" + v) ==
                   to_string(melhor[x]) + "\n");
        }
    }

    // Extremos da fita.
    assert(roda("3\n2 0\n0 1000000000\n2 1\n0 1000000000\n"
                "2 2\n0 1000000000\n") == "1000000000\n500000000\n1\n");
}
