// Problema E: para todo N até 5000, contra a lista de todas as progressões,
// e as contas citadas no texto.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    const int MAX = 5000;
    vector<int> qtd(MAX + 1, 0);  // progressões com cada produto
    for (long long a = 1; a <= MAX; a++)
        for (long long d = 1; a * (a + d) <= MAX; d++) {
            long long p = a * (a + d);
            for (long long x = a + 2 * d; p * x <= MAX; x += d) {
                p *= x;
                qtd[p]++;
            }
        }
    int total = 0;
    for (int n = 1; n <= MAX; n++) {
        total += qtd[n];
        assert(roda(to_string(n) + "\n") == to_string(total) + "\n");
    }
    // Citados no texto: 19! cabe em 10^18 e 20! não; o maior primeiro termo
    // possível é 999999; com a = 1, a maior razão passa de 7 * 10^8.
    const long long N = 1000000000000000000;
    assert(cabe(1, 1, 19, N) && !cabe(1, 1, 20, N));
    assert(cabe(999999, 1, 3, N) && !cabe(1000000, 1, 3, N));
    assert(cabe(1, 700000000, 3, N) && !cabe(1, 710000000, 3, N));
}
