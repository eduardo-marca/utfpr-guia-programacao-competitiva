// Problema F: contra a enumeração das 2^n posições das cartas.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 8 + 1;
        // Poucos valores: muitas cartas repetidas e com faces iguais.
        int valores = rng() % (2 * n) + 1;
        vector<array<int, 2>> c(n);
        string e = to_string(n) + "\n";
        for (auto& x : c) {
            x = {int(rng() % valores) + 1, int(rng() % valores) + 1};
            e += to_string(x[0]) + " " + to_string(x[1]) + "\n";
        }
        long long total = 0;
        for (int m = 0; m < 1 << n; m++) {
            set<int> vistos;
            for (int i = 0; i < n; i++) vistos.insert(c[i][m >> i & 1]);
            total += vistos.size() * vistos.size();
        }
        for (int i = 0; i < n; i++) total = total % MOD * ((MOD + 1) / 2) % MOD;
        assert(roda(e) == to_string(total) + "\n");
    }
}
