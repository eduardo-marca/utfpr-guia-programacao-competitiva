// Compara com a força bruta O(n^2).
#include "scripts/teste_solucao.hpp"
#include "cf-1029c.cpp"
#undef main

int main() {
    mt19937 rng(1029);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 7 + 2;
        vll l(n), r(n);
        string in = to_string(n) + "\n";
        for (int i = 0; i < n; i++) {
            l[i] = rng() % 15, r[i] = l[i] + rng() % 10;
            in += to_string(l[i]) + " " + to_string(r[i]) + "\n";
        }
        ll melhor = 0;
        for (int i = 0; i < n; i++) {
            ll L = LLONG_MIN, R = LLONG_MAX;
            for (int j = 0; j < n; j++)
                if (j != i) L = max(L, l[j]), R = min(R, r[j]);
            melhor = max(melhor, R - L);
        }
        assert(roda(in) == to_string(melhor) + "\n");
    }
}
