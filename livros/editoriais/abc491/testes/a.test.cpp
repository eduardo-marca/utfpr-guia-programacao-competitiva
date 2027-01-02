// Problema A: todos os pares de votos, com a regra escrita de outro jeito.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int v1 = 1; v1 <= 100; v1++)
        for (int v2 = 1; v2 <= 100; v2++) {
            string certo = v1 == v2 ? "DRAW" : max(pair(v1, "ana"s),
                                                   pair(v2, "bia"s)).second;
            string e = "ana " + to_string(v1) + "\nbia " + to_string(v2);
            assert(roda(e + "\n") == certo + "\n");
        }
}
