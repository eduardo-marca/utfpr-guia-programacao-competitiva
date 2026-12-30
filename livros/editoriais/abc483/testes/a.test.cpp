// Problema A: todos os valores de N, imprimindo página por página.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int n = 1; n <= 100; n++) {
        int folhas = 0, livres = 0;  // lados livres na folha atual
        for (int p = 1; p <= n; p++) {
            if (livres == 0) folhas++, livres = 2;
            livres--;
        }
        assert(roda(to_string(n) + "\n") == to_string(folhas) + "\n");
    }
}
