// Problema D: casos aleatórios, com todas as consultas, contra
// Floyd-Warshall no grafo completo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = 2 + rng() % 8, teto = caso % 3 == 0 ? 1000000000 : 12;
        vector<long long> l(n + 1), r(n + 1);
        string ent = to_string(n) + " " + to_string(n * (n - 1)) + "\n";
        for (int i = 2; i <= n; i++)
            l[i] = 1 + rng() % teto, ent += to_string(l[i]) + " ";
        for (int i = 1; i < n; i++)
            r[i] = 1 + rng() % teto, ent += to_string(r[i]) + " ";
        vector<vector<long long>> dist(n + 1, vector<long long>(n + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (i != j) dist[i][j] = j < i ? l[i] : r[i];
        for (int k = 1; k <= n; k++)
            for (int i = 1; i <= n; i++)
                for (int j = 1; j <= n; j++)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
        string esperado;
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (i != j) {
                    ent += "\n" + to_string(i) + " " + to_string(j);
                    esperado += to_string(dist[i][j]) + "\n";
                }
        assert(roda(ent + "\n") == esperado);
    }
}
