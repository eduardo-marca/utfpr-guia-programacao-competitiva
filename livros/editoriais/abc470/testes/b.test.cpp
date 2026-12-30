// Problema B: todas as sequências com N <= 6 e casos aleatórios com
// N <= 100, contra o teste de cada cor final possível.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

void testa(const vector<int>& c) {
    int n = c.size(), melhor = n;
    for (int cor = 1; cor <= n; cor++) {
        int trocas = 0;
        for (int x : c) trocas += x != cor;
        melhor = min(melhor, trocas);
    }
    string ent = to_string(n) + "\n";
    for (int x : c) ent += to_string(x) + " ";
    assert(roda(ent + "\n") == to_string(melhor) + "\n");
}

int main() {
    for (int n = 1; n <= 6; n++) {
        int total = 1;
        for (int i = 0; i < n; i++) total *= n;
        for (int e = 0; e < total; e++) {
            vector<int> c(n);
            for (int i = 0, x = e; i < n; i++, x /= n) c[i] = x % n + 1;
            testa(c);
        }
    }
    mt19937 rng(1);
    for (int caso = 0; caso < 2000; caso++) {
        int n = rng() % 100 + 1, cores = rng() % n + 1;
        vector<int> c(n);
        for (int& x : c) x = rng() % cores + 1;
        testa(c);
    }
}
