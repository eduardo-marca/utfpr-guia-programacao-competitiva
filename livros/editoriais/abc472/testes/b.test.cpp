// Problema B: casos aleatórios contra a conta feita do zero em cada
// marca, e o caso com os maiores valores.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int n = 2 + rng() % (caso % 10 ? 7 : 99);
        int maior = caso % 2 ? 100000 : 5;
        vector<long long> l(n);
        string ent = to_string(n) + "\n";
        for (auto& x : l) {
            x = 1 + rng() % maior;
            ent += to_string(x) + " ";
        }
        long long melhor = LLONG_MAX;
        for (int c = 1; c < n; c++) {
            long long dif = 0;
            for (int i = 0; i < n; i++) dif += i < c ? l[i] : -l[i];
            melhor = min(melhor, abs(dif));
        }
        assert(roda(ent + "\n") == to_string(melhor) + "\n");
    }
    string ent = "99\n";
    for (int i = 0; i < 99; i++) ent += "100000 ";
    assert(roda(ent + "\n") == "100000\n");
}
