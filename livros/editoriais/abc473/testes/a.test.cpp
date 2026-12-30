// Problema A: sequências aleatórias, somando de trás para a frente.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = 2 * (1 + rng() % 50);
        vector<int> a(n);
        string ent = to_string(n) + "\n";
        for (int& x : a) x = 1 + rng() % 100, ent += to_string(x) + " ";
        int soma = 0;
        for (int i = 0; i < n / 2; i++) soma += a.back(), a.pop_back();
        assert(roda(ent) == to_string(soma) + "\n");
    }
}
