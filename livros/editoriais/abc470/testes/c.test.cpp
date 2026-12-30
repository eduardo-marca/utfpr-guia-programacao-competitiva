// Problema C: sequências aleatórias de consultas contra a simulação
// direta, e dois casos com N = Q = 5 * 10^5.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 8 + 1, q = rng() % 60 + 1, peso = rng() % 9 + 1;
        vector<int> a(n + 1, 0);
        string ent = to_string(n) + " " + to_string(q) + "\n", esperado;
        for (int i = 0; i < q; i++) {
            if ((int)(rng() % 10) < peso) {
                int x = rng() % n + 1;
                a[x]++;
                ent += "1 " + to_string(x) + "\n";
            } else {
                for (int& v : a) v = max(0, v - 1);
                ent += "2\n";
            }
            int x = 0;
            for (int v : a) x ^= v;
            esperado += to_string(x) + "\n";
        }
        assert(roda(ent) == esperado);
    }

    const int q = 500000;
    // Metade soma 1 em índices diferentes; a outra metade diminui tudo.
    string ent = to_string(q) + " " + to_string(q) + "\n", esperado;
    for (int i = 1; i <= q / 2; i++) {
        ent += "1 " + to_string(i) + "\n";
        esperado += i % 2 ? "1\n" : "0\n";
    }
    for (int i = 0; i < q / 2; i++) ent += "2\n", esperado += "0\n";
    assert(roda(ent) == esperado);

    // Um só índice, que sobe até q / 2 e depois desce até 0.
    ent = "1 " + to_string(q) + "\n", esperado = "";
    for (int i = 1; i <= q / 2; i++) {
        ent += "1 1\n";
        esperado += to_string(i) + "\n";
    }
    for (int i = q / 2 - 1; i >= 0; i--) {
        ent += "2\n";
        esperado += to_string(i) + "\n";
    }
    assert(roda(ent) == esperado);
}
