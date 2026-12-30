// Problema C: casos aleatórios com volumes pequenos contra a mochila por
// volume, e o caso máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = 1 + rng() % 10, w = 1 + rng() % 60;
        vector<long long> dp(w + 1, 0);
        string ent = to_string(n) + " " + to_string(w) + "\n";
        for (int i = 0; i < n; i++) {
            int a = 1 + rng() % (caso % 2 ? 1000000000 : 20);
            int b = 1 + rng() % 30;
            ent += to_string(a) + " " + to_string(b) + "\n";
            for (int s = w; s >= b; s--) dp[s] = max(dp[s], dp[s - b] + a);
        }
        assert(roda(ent) == to_string(dp[w]) + "\n");
    }
    // 20 pratos iguais, todos cabem: a resposta não cabe em int.
    string ent = "20 1000000000\n";
    for (int i = 0; i < 20; i++) ent += "1000000000 50000000\n";
    assert(roda(ent) == "20000000000\n");
}
