// Problema A: as 3 entradas possíveis.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int x = 1; x <= 3; x++) {
        const int y = stoi(roda(to_string(x) + "\n"));
        assert(1 <= y && y <= 3 && y != x);
    }
}
