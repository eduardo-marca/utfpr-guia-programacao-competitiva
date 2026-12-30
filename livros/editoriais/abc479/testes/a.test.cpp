// Problema A: casos aleatórios contra a soma com passo 2.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 2000; caso++) {
        int n = 1 + rng() % 100;
        vector<int> a(n);
        string ent = to_string(n) + "\n";
        for (int& v : a) v = 1 + rng() % 100, ent += to_string(v) + " ";
        int soma = 0;
        for (int i = 0; i < n; i += 2) soma += a[i];
        assert(roda(ent) == to_string(soma) + "\n");
    }
}
