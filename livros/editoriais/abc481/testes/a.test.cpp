// Problema A: todas as 81 entradas, contra o tamanho da soma como texto.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int a = 1; a <= 9; a++)
        for (int b = 1; b <= 9; b++) {
            string e = to_string(a) + " " + to_string(b) + "\n";
            assert(roda(e) == to_string(to_string(a + b).size()) + "\n");
        }
}
