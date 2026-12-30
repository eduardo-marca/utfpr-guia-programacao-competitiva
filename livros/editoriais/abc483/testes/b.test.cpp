// Problema B: contra o acompanhamento de cada carta pela fórmula da posição
// (a carta da posição p <= K vai para K + 1 - p e muda de lado).
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int lim = caso < 2900 ? 8 : 100;
        int n = rng() % lim + 1, q = rng() % lim + 1;
        string e = to_string(n) + " " + to_string(q) + "\n";
        vector<int> k(q);
        for (int& x : k) {
            x = rng() % n + 1;
            e += to_string(x) + " ";
        }
        vector<int> fim(n + 1);
        for (int c = 1; c <= n; c++) {
            int p = c, lado = 1;
            for (int x : k)
                if (p <= x) p = x + 1 - p, lado = -lado;
            fim[p] = lado * c;
        }
        string s;
        for (int p = 1; p <= n; p++) s += to_string(fim[p]) + "\n";
        assert(roda(e + "\n") == s);
    }
}
