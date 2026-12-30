// Problema A: as 24 grades possíveis, contra a distância entre as casas.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    string s = "ABCD";
    int sim = 0;
    do {
        int a = s.find('A'), d = s.find('D');
        bool viz = abs(a / 2 - d / 2) + abs(a % 2 - d % 2) == 1;
        sim += viz;
        assert(roda(s.substr(0, 2) + "\n" + s.substr(2) + "\n") ==
               (viz ? "Yes\n" : "No\n"));
    } while (next_permutation(s.begin(), s.end()));
    assert(sim == 16);
}
