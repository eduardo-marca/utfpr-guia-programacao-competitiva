// Compara com testar todos os subconjuntos (n pequeno).
#include "scripts/teste_solucao.hpp"
#include "cf-577b.cpp"
#undef main

int main() {
    assert(roda("3 5\n1 2 3\n") == "YES\n");
    assert(roda("1 6\n5\n") == "NO\n");
    mt19937 rng(577);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 12 + 1, m = rng() % 15 + 2;
        vi a(n);
        string in = to_string(n) + " " + to_string(m) + "\n";
        for (int& x : a) x = rng() % 1000000000, in += to_string(x) + " ";
        bool ok = false;
        for (int S = 1; S < (1 << n) && !ok; S++) {
            ll s = 0;
            for (int i = 0; i < n; i++) if (S >> i & 1) s += a[i];
            ok = s % m == 0;
        }
        assert(roda(in + "\n") == (ok ? "YES\n" : "NO\n"));
    }
}
