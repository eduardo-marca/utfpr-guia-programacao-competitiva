// Compara com a enumeração de todas as sequências (n <= 16) e com a
// fórmula pela reflexão, C(n, n/2) - C(n, n/2 + 1).
#include "scripts/teste_solucao.hpp"
#include "cses-2064.cpp"
#undef main

int main() {
    assert(roda("6\n") == "5\n");
    Comb c(100);
    for (int n = 1; n <= 16; n++) {
        ll cnt = 0;
        for (int s = 0; s < (1 << n); s++) {
            int h = 0;
            bool ok = true;
            for (int i = 0; i < n; i++) {
                h += (s >> i & 1) ? 1 : -1;
                if (h < 0) ok = false;
            }
            cnt += ok && h == 0;
        }
        assert(roda(to_string(n) + "\n") == to_string(cnt) + "\n");
        if (n % 2 == 0)
            assert(cnt == c.C(n, n / 2) - c.C(n, n / 2 + 1));
    }
    // texto: das C(6, 3) = 20 sequências com 3 de cada, 15 são ruins
    assert(c.C(6, 3) == 20 && c.C(6, 4) == 15);
}
