// Compara com uma simulação em vetor O(n m) e confere o erro do texto
// (erase pelo valor apaga todas as cópias).
#include "scripts/teste_solucao.hpp"
#include "cses-1091.cpp"
#undef main

int main() {
    assert(roda("6 5\n10 4 7 7 2 9\n7 7 7 1 100\n") == "7\n7\n4\n-1\n10\n");
    multiset<int> ms = {7, 7, 4};
    ms.erase(7);
    assert(sz(ms) == 1);  // as duas cópias de 7 sumiram
    mt19937 rng(1091);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 8 + 1, m = rng() % 8 + 1;
        vll h(n);
        string in = to_string(n) + " " + to_string(m) + "\n", esp;
        for (ll& x : h) x = rng() % 10 + 1, in += to_string(x) + " ";
        in += "\n";
        for (int i = 0; i < m; i++) {
            ll c = rng() % 12 + 1;
            in += to_string(c) + " ";
            int melhor = -1;
            for (int j = 0; j < sz(h); j++)
                if (h[j] <= c && (melhor < 0 || h[j] > h[melhor])) melhor = j;
            if (melhor < 0) esp += "-1\n";
            else esp += to_string(h[melhor]) + "\n", h.erase(h.begin() + melhor);
        }
        assert(roda(in + "\n") == esp);
    }
}
