// Problema B: contra todos os subconjuntos de 3 coberturas, com N <= 10. No
// fim, N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(478);
    for (int caso = 0; caso < 2000; caso++) {
        int n = 3 + rng() % 8, v = 6 + rng() % (3 * n - 8);
        int lim = caso % 2 ? 5 : 1000000;
        vector<int> w(n);
        for (int& x : w) x = 1 + rng() % lim;
        int certo = 0;
        for (int m = 0; m < 1 << n; m++) {
            if (__builtin_popcount(m) != 3) continue;
            int preco = 0, soma = 0;
            for (int i = 0; i < n; i++)
                if (m >> i & 1) preco += i + 1, soma += w[i];
            if (preco <= v) certo = max(certo, soma);
        }
        string e = to_string(n) + " " + to_string(v) + "\n";
        for (int x : w) e += to_string(x) + " ";
        assert(roda(e + "\n") == to_string(certo) + "\n");
    }

    string e = "100 297\n";
    for (int i = 0; i < 100; i++) e += "1000000 ";
    assert(roda(e + "\n") == "3000000\n");
}
