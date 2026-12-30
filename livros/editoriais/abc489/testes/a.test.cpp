// Problema A: todos os dias possíveis, abrindo as portas uma a uma.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int d = 1; d <= 24; d++) {
        set<int> fechadas;
        for (int p = 1; p <= 24; p++) fechadas.insert(p);
        for (int dia = 1; dia <= d; dia++) fechadas.erase(dia);
        assert(roda(to_string(d) + "\n") == to_string(fechadas.size()) + "\n");
    }
}
