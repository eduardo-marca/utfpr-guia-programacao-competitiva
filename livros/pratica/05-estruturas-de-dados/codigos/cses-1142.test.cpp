// Compara com a força bruta O(n^2) (cada início, mínimo acumulado).
#include "scripts/teste_solucao.hpp"
#include "cses-1142.cpp"
#undef main

int main() {
    assert(roda("8\n4 1 5 3 3 2 4 1\n") == "10\n");
    // exemplo do texto
    assert(roda("6\n2 4 4 1 3 3\n") == "8\n");
    mt19937 rng(1142);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 10 + 1;
        vll h(n);
        string in = to_string(n) + "\n";
        for (ll& x : h) x = rng() % 5 + 1, in += to_string(x) + " ";
        ll m = 0;
        for (int l = 0; l < n; l++) {
            ll mn = LLONG_MAX;
            for (int r = l; r < n; r++)
                mn = min(mn, h[r]), m = max(m, mn * (r - l + 1));
        }
        assert(roda(in + "\n") == to_string(m) + "\n");
    }
    string in = "200000\n";
    for (int i = 0; i < 200000; i++) in += "1000000000 ";
    assert(roda(in + "\n") == "200000000000000\n");
}
