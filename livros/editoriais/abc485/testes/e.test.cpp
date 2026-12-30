// Problema E: grafos aleatórios pequenos contra uma BFS em que o estado é
// a última estrada usada; e um caso grande em que muitas estradas chegam e
// saem da mesma cidade.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    int impossiveis = 0, repetem = 0;
    for (int caso = 0; caso < 60000; caso++) {
        int n = 2 + rng() % 6, m = 1 + rng() % 14;
        int cores = 1 + rng() % min(m, 4);
        vector<array<int, 3>> e(m);
        string ent = to_string(n) + " " + to_string(m) + "\n";
        for (auto& [u, v, c] : e) {
            u = 1 + rng() % n;
            do v = 1 + rng() % n; while (v == u);
            c = 1 + rng() % cores;
            ent += to_string(u) + " " + to_string(v) + " " + to_string(c) +
                   "\n";
        }
        vector<int> dist(m, -1), fila;
        for (int i = 0; i < m; i++)
            if (e[i][0] == 1) dist[i] = 1, fila.push_back(i);
        int esperado = -1;
        for (size_t q = 0; q < fila.size(); q++) {
            int i = fila[q];
            if (e[i][1] == n) {
                esperado = dist[i];
                break;
            }
            for (int k = 0; k < m; k++)
                if (dist[k] == -1 && e[k][0] == e[i][1] && e[k][2] != e[i][2])
                    dist[k] = dist[i] + 1, fila.push_back(k);
        }
        impossiveis += esperado == -1;
        repetem += esperado >= n;  // algum caminho mínimo repete cidade
        assert(roda(ent) == to_string(esperado) + "\n");
    }
    assert(impossiveis > 1000 && repetem > 10);

    // 1 -> 2 por muitas estradas da cor 1; de 2 saem muitas da cor 1. Só a
    // volta por 3 permite usá-las: 1 -> 2 -> 3 -> 2 -> 4.
    string ent = "4 200000\n";
    for (int i = 0; i < 99999; i++) ent += "1 2 1\n2 4 1\n";
    ent += "2 3 2\n3 2 3\n";
    assert(roda(ent) == "4\n");
}
