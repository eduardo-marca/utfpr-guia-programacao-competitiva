// Problema B: simula as operações, escolhendo os pares ao acaso.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = 1 + rng() % (caso % 2 ? 10 : 100);
        int maior = 1 + rng() % (caso % 2 ? 5 : 100);
        vector<int> a(n);
        string ent = to_string(n) + "\n";
        for (int& x : a) x = 1 + rng() % maior, ent += to_string(x) + " ";
        while (true) {
            vector<pair<int, int>> pares;
            for (int i = 0; i < (int)a.size(); i++)
                for (int j = i + 1; j < (int)a.size(); j++)
                    if (a[i] == a[j]) pares.push_back({i, j});
            if (pares.empty()) break;
            auto [i, j] = pares[rng() % pares.size()];
            a.erase(a.begin() + j);
            a.erase(a.begin() + i);
        }
        int soma = accumulate(a.begin(), a.end(), 0);
        assert(roda(ent) == to_string(soma) + "\n");
    }
}
