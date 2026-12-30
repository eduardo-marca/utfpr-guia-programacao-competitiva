// Compara com a enumeração das permutações (n <= 9) e com a fórmula
// de inclusão-exclusão.
#include "scripts/teste_solucao.hpp"
#include "cses-1717.cpp"
#undef main

int main() {
    assert(roda("4\n") == "9\n");
    for (int n = 1; n <= 9; n++) {
        vi p(n);
        iota(all(p), 0);
        ll c = 0;
        do {
            bool ok = true;
            for (int i = 0; i < n; i++) ok &= p[i] != i;
            c += ok;
        } while (next_permutation(all(p)));
        // inclusão-exclusão: sum (-1)^k n! / k!
        ll f = 1, s = 0;
        for (int i = 1; i <= n; i++) f *= i;
        for (int k = 0, fk = 1; k <= n; k++, fk *= max(k, 1))
            s += (k % 2 ? -1 : 1) * (f / fk);
        assert(c == s && roda(to_string(n) + "\n") == to_string(c) + "\n");
    }
    // texto: D(n)/n! se aproxima de 1/e
    assert(roda("9\n") == "133496\n");
    assert(fabs(133496.0 / 362880 - exp(-1.0)) < 1e-6);
}
