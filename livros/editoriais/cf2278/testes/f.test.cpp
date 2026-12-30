// Problema F: contra a enumeração de todos os vetores não crescentes, para
// todo n <= 7 e m <= 8; depois, os maiores limites.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

// Completa a sequência a partir de "ultimo" e conta as que somam m.
int conta(int faltam, int ultimo, int soma, int m) {
    if (faltam == 0) return soma == m;
    int total = 0;
    for (int v = 1; v <= ultimo; v++)
        total += conta(faltam - 1, v, soma + ultimo % v, m);
    return total;
}

int main() {
    assert(roda("1\n4 3\n") == "5\n");  // exemplo do texto
    for (int n = 2; n <= 7; n++)
        for (int m = 1; m <= 8; m++) {
            int certo = 0;
            for (int a1 = 1; a1 <= m + 2; a1++) certo += conta(n - 1, a1, 0, m);
            assert(roda("1\n" + to_string(n) + " " + to_string(m) + "\n") ==
                   to_string(certo) + "\n");
        }

    auto inicio = chrono::steady_clock::now();
    roda("1\n4000 4000\n");
    chrono::duration<double> d = chrono::steady_clock::now() - inicio;
    assert(d.count() < 2);
}
