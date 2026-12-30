// Compara com a força bruta (todos os subconjuntos).
#include "scripts/teste_solucao.hpp"
#include "cf-888e.cpp"
#undef main

int main() {
    // exemplo do texto: esquerda {0, 4, 5, 9}, direita {0, 2, 6, 10};
    // o melhor é 5 + 6 = 11 (ou 9 + 2 = 11)
    assert(roda("4 14\n4 5 6 10\n") == "11\n");
    mt19937 rng(888);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 12 + 1;
        ll m = rng() % 50 + 1;
        if (t % 3 == 0) m = rng() % 1000000000 + 1;
        vll a(n);
        string in = to_string(n) + " " + to_string(m) + "\n";
        for (ll& v : a) v = rng() % 1000000000 + 1, in += to_string(v) + " ";
        ll melhor = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            ll s = 0;
            for (int i = 0; i < n; i++)
                if (mask >> i & 1) s += a[i];
            melhor = max(melhor, s % m);
        }
        assert(roda(in + "\n") == to_string(melhor) + "\n");
    }
    // n = 35 roda rápido (cerca de 2^18 somas por metade)
    string in = "35 1000000000\n";
    for (int i = 0; i < 35; i++) in += to_string(999999937 - 2 * i) + " ";
    assert(!roda(in + "\n").empty());
}
