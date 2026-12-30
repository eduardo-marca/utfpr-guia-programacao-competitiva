// Compara com a força bruta (aumenta x enquanto o dinheiro dá).
#include "scripts/teste_solucao.hpp"
#include "cf-371c.cpp"
#undef main

int main() {
    mt19937 rng(371);
    for (int t = 0; t < 3000; t++) {
        string rec;
        int len = rng() % 5 + 1;
        for (int i = 0; i < len; i++) rec += "BSC"[rng() % 3];
        ll n[3], p[3], r = rng() % 60, need[3] = {0, 0, 0};
        for (char c : rec) need[c == 'B' ? 0 : c == 'S' ? 1 : 2]++;
        for (int i = 0; i < 3; i++) n[i] = rng() % 8, p[i] = rng() % 5 + 1;
        ll x = 0;
        while (true) {
            ll c = 0;
            for (int i = 0; i < 3; i++)
                c += max(0LL, (x + 1) * need[i] - n[i]) * p[i];
            if (c > r) break;
            x++;
        }
        string in = rec + "\n" + to_string(n[0]) + " " + to_string(n[1]) +
                    " " + to_string(n[2]) + "\n" + to_string(p[0]) + " " +
                    to_string(p[1]) + " " + to_string(p[2]) + "\n" +
                    to_string(r) + "\n";
        assert(roda(in) == to_string(x) + "\n");
    }
    // extremos: receita de uma letra, tudo barato, r = 1e12
    assert(roda("B\n100 100 100\n1 1 1\n1000000000000\n") ==
           "1000000000100\n");
    // receita longa e cara: 100 letras C, preço 100
    assert(roda(string(100, 'C') + "\n1 1 1\n100 100 100\n1000000000000\n") ==
           "100000000\n");
}
