// Compara com a força bruta (todos os subconjuntos) para n <= 20 e
// confere um valor grande com a fórmula do inverso de 2.
#include "scripts/teste_solucao.hpp"
#include "cses-1093.cpp"
#undef main

int main() {
    for (int n = 1; n <= 20; n++) {
        int total = n * (n + 1) / 2;
        ll formas = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int s = 0;
            for (int i = 0; i < n; i++)
                if (mask >> i & 1) s += i + 1;
            formas += (2 * s == total);
        }
        assert(roda(to_string(n) + "\n") == to_string(formas / 2) + "\n");
    }
    // n = 500: todos os subconjuntos de 1..n (com o n) vezes o inverso de 2
    int n = 500, alvo = n * (n + 1) / 4;
    vll c(alvo + 1, 0);
    c[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int s = alvo; s >= i; s--) c[s] = (c[s] + c[s - i]) % MOD;
    ll esperado = c[alvo] * ((MOD + 1) / 2) % MOD;
    assert(roda("500\n") == to_string(esperado) + "\n");
}
