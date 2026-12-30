// Problema A: as três entradas possíveis.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    assert(roda("B\n") == "Y\n");
    assert(roda("Y\n") == "R\n");
    assert(roda("R\n") == "B\n");
}
