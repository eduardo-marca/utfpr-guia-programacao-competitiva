// Problema B: todos os preços de 1 a 10^5, um por vez, e listas
// aleatórias, contra a simulação com cédulas e com o menor número de moedas
// calculado por programação dinâmica.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    // moedas[v]: menor quantidade para o troco v, e como ela é formada.
    vector<array<int, 4>> moedas(1000, {INT_MAX, 0, 0, 0});
    moedas[0] = {0, 0, 0, 0};
    const int valor[3] = {1, 10, 100};
    for (int v = 1; v < 1000; v++)
        for (int k = 0; k < 3; k++) {
            if (v < valor[k]) continue;
            array<int, 4> c = moedas[v - valor[k]];
            c[0]++, c[k + 1]++;
            if (c[0] < moedas[v][0]) moedas[v] = c;
        }
    auto testa = [&](const vector<int>& a) {
        array<int, 3> total = {0, 0, 0};
        string ent = to_string(a.size()) + "\n";
        for (int x : a) {
            ent += to_string(x) + " ";
            int pago = 0;
            while (pago < x) pago += 1000;
            for (int k = 0; k < 3; k++) total[k] += moedas[pago - x][k + 1];
        }
        assert(roda(ent + "\n") == to_string(total[0]) + " " +
               to_string(total[1]) + " " + to_string(total[2]) + "\n");
    };
    for (int a = 1; a <= 100000; a++) testa({a});
    mt19937 rng(1);
    for (int caso = 0; caso < 300; caso++) {
        vector<int> a(1 + rng() % 1000);
        for (int& x : a) x = 1 + rng() % 100000;
        testa(a);
    }
}
