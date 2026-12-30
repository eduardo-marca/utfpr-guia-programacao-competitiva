// Compara com a força bruta (todos os subconjuntos) em casos pequenos.
#include "scripts/teste_solucao.hpp"
#include "cses-1140.cpp"
#undef main

int main() {
    mt19937 rng(1140);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 9 + 1;
        vector<array<ll, 3>> p(n);
        string e = to_string(n) + "\n";
        for (auto& [a, b, r] : p) {
            a = rng() % 12 + 1, b = a + rng() % 4, r = rng() % 10 + 1;
            e += to_string(a) + " " + to_string(b) + " " + to_string(r) + "\n";
        }
        ll melhor = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            ll soma = 0;
            bool ok = true;
            for (int i = 0; i < n; i++) {
                if (!(mask >> i & 1)) continue;
                soma += p[i][2];
                for (int j = 0; j < i; j++)
                    if ((mask >> j & 1) && p[i][0] <= p[j][1] &&
                        p[j][0] <= p[i][1])
                        ok = false;
            }
            if (ok) melhor = max(melhor, soma);
        }
        assert(roda(e) == to_string(melhor) + "\n");
    }
}
