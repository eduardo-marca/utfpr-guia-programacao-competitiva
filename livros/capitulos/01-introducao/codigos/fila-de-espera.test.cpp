// Contra a simulação minuto a minuto.
#include "scripts/teste_solucao.hpp"
#include "fila-de-espera.cpp"
#undef main

int main() {
    mt19937 rng(7);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 6;
        vector<pll> c(n);
        for (auto& [t, d] : c) t = rng() % 12, d = 1 + rng() % 5;
        sort(all(c), [](pll a, pll b) { return a.first < b.first; });
        string ent = to_string(n) + "\n";
        for (auto [t, d] : c) ent += to_string(t) + " " + to_string(d) + "\n";
        ll maior = 0, resta = 0, prox = 0;
        for (ll agora = 0; prox < n; agora++) {
            if (resta == 0 && c[prox].first <= agora) {
                maior = max(maior, agora - c[prox].first);
                resta = c[prox++].second;
            }
            if (resta > 0) resta--;
        }
        assert(roda(ent) == to_string(maior) + "\n");
    }
    // valores que não cabem em int: n clientes no instante 1, 1e9 minutos
    assert(roda("4\n1 1000000000\n1 1000000000\n1 1000000000\n1 1\n") ==
           "3000000000\n");
}
