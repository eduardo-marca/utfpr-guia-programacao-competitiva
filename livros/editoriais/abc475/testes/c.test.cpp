// Problema C: casos aleatórios com N <= 7 contra Dijkstra nos estados
// (cidade atual, conjunto de cidades visitadas); e N = 8000.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

string entrada(int n, int s, long long lim, const vector<int>& a) {
    string ent = to_string(n) + " " + to_string(s) + " " + to_string(lim) + "\n";
    for (int x : a) ent += to_string(x) + " ";
    return ent + "\n";
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = 2 + rng() % 6, s = 1 + rng() % n, lim = rng() % 50;
        vector<int> a(n - 1);
        for (int& x : a) x = 1 + rng() % 9;

        typedef array<int, 3> Estado;  // distância, cidade, conjunto
        vector<vector<int>> dist(n, vector<int>(1 << n, INT_MAX));
        priority_queue<Estado, vector<Estado>, greater<Estado>> fila;
        fila.push({0, s - 1, 1 << (s - 1)});
        int melhor = 0;
        while (!fila.empty()) {
            auto [d, v, conj] = fila.top();
            fila.pop();
            if (d > lim || dist[v][conj] <= d) continue;
            dist[v][conj] = d;
            melhor = max(melhor, __builtin_popcount(conj));
            if (v > 0) fila.push({d + a[v - 1], v - 1, conj | 1 << (v - 1)});
            if (v + 1 < n) fila.push({d + a[v], v + 1, conj | 1 << (v + 1)});
        }
        assert(roda(entrada(n, s, lim, a)) == to_string(melhor) + "\n");
    }

    // Do texto: ir sempre à cidade nova mais próxima visitaria só 2.
    assert(roda(entrada(4, 2, 4, {2, 3, 1})) == "3\n");

    // N = 8000, estradas de 10^9, partindo de 4000: o lado menor tem 3999
    // estradas, e visitar tudo custa (7999 + 3999) * 10^9.
    vector<int> a(7999, 1000000000);
    const long long tudo = 11998000000000LL;
    assert(roda(entrada(8000, 4000, tudo, a)) == "8000\n");
    assert(roda(entrada(8000, 4000, tudo - 1, a)) == "7999\n");
}
