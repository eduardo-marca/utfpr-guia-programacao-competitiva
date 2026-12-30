// Exemplos da prova e casos do texto (a DP é testada na apostila).
#include "scripts/teste_solucao.hpp"
#include "final2022-f.cpp"
#undef main

int main() {
    assert(roda("4\n2 3\n2 1\n2 4\n4\n1 2\n2 3\n3 4\n") == "N\n");
    assert(roda("1\n1\n") == "Y\n");
    assert(roda("1\n2\n1 2\n") == "N\n");
    // texto: o guloso daria à folha o vizinho que continua (caminho de 4,
    // com T2 enraizada no vértice 1, que tem uma folha e um caminho)
    assert(roda("4\n1 2\n2 3\n1 4\n4\n1 2\n1 3\n3 4\n") == "Y\n");
}
