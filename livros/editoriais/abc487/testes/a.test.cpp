// Problema A: todas as entradas válidas. A altura em polegadas é somada
// polegada a polegada, em décimos de milímetro.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int a = 1; a <= 100; a++)
        for (int b = 1; b <= 300; b++) {
            int x = 0, y = 0;
            for (int i = 0; i < a; i++) x += 254;
            for (int i = 0; i < b; i++) y += 100;
            if (x == y) continue;  // a entrada garante alturas diferentes
            assert(roda(to_string(a) + " " + to_string(b) + "\n") ==
                   (x > y ? "A\n" : "B\n"));
        }
    // No editorial: 50 polegadas são exatamente 127 cm.
    assert(254 * 50 == 100 * 127);
}
