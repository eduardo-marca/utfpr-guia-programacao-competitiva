// Problema D: contra as 2^n escolhas de quem recebe o que quer.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 9 + 2;
        vector<int> a(n);
        string e = to_string(n) + "\n";
        for (int i = 0; i < n; i++) {
            a[i] = (i + 1 + rng() % (n - 1)) % n;
            e += to_string(a[i] + 1) + " ";
        }
        int melhor = 0;
        for (int m = 0; m < 1 << n; m++) {
            int usados = 0;
            for (int i = 0; i < n; i++)
                usados |= 1 << (m >> i & 1 ? a[i] : i);
            if (usados == (1 << n) - 1)  // n presentes diferentes
                melhor = max(melhor, __builtin_popcount(m));
        }
        assert(roda(e) == to_string(melhor) + "\n");
    }

    // Tamanho máximo: um ciclo só; depois, uma cauda longa.
    int n = 200000;
    string ciclo = to_string(n) + "\n", cauda = ciclo;
    for (int i = 1; i <= n; i++) {
        ciclo += to_string(i % n + 1) + " ";
        cauda += to_string(i == 1 ? 2 : i - 1) + " ";
    }
    assert(roda(ciclo) == "200000\n");
    assert(roda(cauda) == "2\n");
}
