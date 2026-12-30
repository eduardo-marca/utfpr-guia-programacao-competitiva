// Problema E: casos aleatórios pequenos, com todos os pares, contra
// Floyd-Warshall; e casos com N = 2 * 10^5 e resposta conhecida.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int n = 3 + rng() % 7;
        int ma = caso % 5 ? 1 + rng() % 20 : 1000000000;
        int mb = caso % 5 ? 1 + rng() % 60 : 1000000000;
        vector<vector<long long>> dist(n + 1, vector<long long>(n + 1, 1e18));
        for (int i = 0; i <= n; i++) dist[i][i] = 0;
        string ent = to_string(n) + " " + to_string(n * (n + 1) / 2) + "\n";
        auto aresta = [&](int u, int v, int peso) {
            dist[u][v] = dist[v][u] = peso;
            ent += to_string(peso) + " ";
        };
        for (int i = 0; i < n; i++) aresta(i, (i + 1) % n, 1 + rng() % ma);
        ent += "\n";
        for (int i = 0; i < n; i++) aresta(i, n, 1 + rng() % mb);
        ent += "\n";
        for (int k = 0; k <= n; k++)
            for (int i = 0; i <= n; i++)
                for (int j = 0; j <= n; j++)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
        string esperado;
        for (int s = 0; s <= n; s++)
            for (int t = s + 1; t <= n; t++) {
                ent += to_string(s + 1) + " " + to_string(t + 1) + "\n";
                esperado += to_string(dist[s][t]) + "\n";
            }
        assert(roda(ent) == esperado);
    }

    // Borda de peso 1 e uma única aresta barata até o centro, no vértice p.
    const int n = 200000;
    for (int p : {1, n / 3, n}) {
        string ent = to_string(n) + " " + to_string(n) + "\n", esperado;
        for (int i = 1; i <= n; i++) ent += "1 ";
        ent += "\n";
        for (int i = 1; i <= n; i++) ent += i == p ? "1 " : "1000000000 ";
        ent += "\n";
        for (int s = 1; s <= n; s++) {
            ent += to_string(s) + " " + to_string(n + 1) + "\n";
            int d = abs(s - p);
            esperado += to_string(min(d, n - d) + 1) + "\n";
        }
        assert(roda(ent) == esperado);
    }
}
