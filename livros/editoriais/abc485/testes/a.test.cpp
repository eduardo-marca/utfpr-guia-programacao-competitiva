// Problema A: todas as entradas válidas, comparando as distâncias. Dois
// pontos estão do mesmo lado do 0 se |a - b| < |a| + |b|.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int a = -100; a <= 100; a++)
        for (int b = -100; b <= 100; b++) {
            if (a == 0 || b == 0 || a == b) continue;
            bool lado = abs(a - b) < abs(a) + abs(b);
            assert(roda(to_string(a) + " " + to_string(b) + "\n") ==
                   (lado ? "Yes\n" : "No\n"));
        }
}
