// Problema B: contra a comparação de cada grupo, depois de ordenado, com os
// assentos que ele deveria ter.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    int sim = 0;
    for (int caso = 0; caso < 20000; caso++) {
        const int n = 10 + rng() % 91;
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        for (int i = 0; i < n; i += 10)
            shuffle(p.begin() + i, p.begin() + min(n, i + 10), rng);
        // Metade dos casos leva uma troca, que pode ou não estragar a ordem.
        if (caso % 2) swap(p[rng() % n], p[rng() % n]);

        bool ok = true;
        for (int i = 0; i < n; i += 10) {
            vector<int> g(p.begin() + i, p.begin() + min(n, i + 10));
            sort(g.begin(), g.end());
            for (int j = 0; j < (int)g.size(); j++) ok &= g[j] == i + j + 1;
        }
        string e = to_string(n) + "\n";
        for (int x : p) e += to_string(x) + " ";
        assert(roda(e + "\n") == (ok ? "Yes\n" : "No\n"));
        sim += ok;
    }
    assert(sim > 1000 && sim < 19000);
}
