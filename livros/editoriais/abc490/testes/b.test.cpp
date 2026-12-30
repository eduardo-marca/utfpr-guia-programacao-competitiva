// Problema B: contra a simulação literal dos giros, um por vez.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = caso % 100 + 1, cores = rng() % 8 + 1;
        vector<int> a(n), b(n);
        string e = to_string(n) + "\n";
        for (int& c : a) e += to_string(c = rng() % cores + 1) + " ";
        for (int& c : b) e += to_string(c = rng() % cores + 1) + " ";
        int certo = 0;
        for (int giro = 0; giro < n; giro++) {
            int iguais = 0;
            for (int i = 0; i < n; i++) iguais += a[i] == b[i];
            certo = max(certo, iguais);
            b.insert(b.begin(), b.back());  // o último vai para a posição 1
            b.pop_back();
        }
        assert(roda(e) == to_string(certo) + "\n");
    }
}
