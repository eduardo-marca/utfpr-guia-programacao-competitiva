// Problema B: contra uma matriz que marca quem jogou contra quem.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = caso % 2 ? rng() % 5 + 2 : rng() % 99 + 2;
        int m = rng() % 100 + 1;
        vector<vector<bool>> jogou(n, vector<bool>(n));
        string e = to_string(n) + " " + to_string(m) + "\n";
        for (int i = 0; i < m; i++) {
            int a = rng() % n, b = (a + 1 + rng() % (n - 1)) % n;
            jogou[a][b] = jogou[b][a] = true;
            e += to_string(a + 1) + " " + to_string(b + 1) + "\n";
        }
        int total = 0;
        for (int a = 0; a < n; a++)
            for (int b = a + 1; b < n; b++) total += jogou[a][b];
        assert(roda(e) == to_string(total) + "\n");
    }
}
