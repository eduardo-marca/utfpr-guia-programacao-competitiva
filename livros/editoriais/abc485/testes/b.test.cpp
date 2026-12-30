// Problema B: gera a tabela de cada torneira e de cada ralo entupido, para
// todos os tamanhos até 12 x 12, e nos casos 100 x 100, 2 x 100 e 100 x 2.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

void testa(int n, int m) {
    for (int q = 0; q < n + m; q++) {
        string ent = to_string(n) + " " + to_string(m) + "\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++)
                ent += (i == q || n + j == q) ? 'x' : 'o';
            ent += '\n';
        }
        string esperado = q < n ? "Faucet " + to_string(q + 1)
                                : "Drain " + to_string(q - n + 1);
        assert(roda(ent) == esperado + "\n");
    }
}

int main() {
    for (int n = 2; n <= 12; n++)
        for (int m = 2; m <= 12; m++) testa(n, m);
    testa(100, 100);
    testa(2, 100);
    testa(100, 2);
}
