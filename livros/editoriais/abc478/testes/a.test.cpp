// Problema A: todas as entradas com N <= 100 e M <= 400, contra a simulação.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int n = 1; n <= 100; n++)
        for (int m = 1; m <= 400; m++) {
            vector<int> uvas(n, 0);
            for (int i = 0; i < m; i++) uvas[i % n]++;
            string certo;
            for (int u : uvas) certo += to_string(u) + "\n";
            assert(roda(to_string(n) + " " + to_string(m) + "\n") == certo);
        }
}
