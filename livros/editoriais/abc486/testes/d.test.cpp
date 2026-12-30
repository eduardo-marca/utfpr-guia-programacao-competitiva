// Problema D: contra a escolha de todos os subconjuntos de monstros.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 10 + 1, maxl = rng() % 7 + 1;
        vector<int> l(n), p(n);
        string e = to_string(n) + "\n";
        for (int i = 0; i < n; i++) {
            l[i] = rng() % maxl + 1, p[i] = rng() % 20 + 1;
            e += to_string(l[i]) + " " + to_string(p[i]) + "\n";
        }
        int certo = INT_MAX;
        for (int mask = 1 << (n - 1); mask < 1 << n; mask++) {
            int nivel = 1, gasto = 0;
            bool ok = true;
            for (int i = 0; i < n; i++)
                if (mask >> i & 1) {
                    ok &= l[i] <= nivel;
                    nivel++, gasto += p[i];
                }
            if (ok) certo = min(certo, gasto);
        }
        assert(roda(e) ==
               to_string(certo == INT_MAX ? -1 : certo) + "\n");
    }

    // Caso grande: é preciso derrotar todos, e a soma não cabe em int.
    int n = 6000;
    string e = to_string(n) + "\n";
    for (int i = 1; i <= n; i++) e += to_string(i) + " 1000000000\n";
    assert(roda(e) == "6000000000000\n");
}
