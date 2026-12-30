// Problema F: contra um Dijkstra nos conjuntos de arestas já pintadas, que
// simula as operações do enunciado.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 6000; caso++) {
        int n = rng() % 6 + 2, k = rng() % (n - 1) + 1;
        int maxc = rng() % 2 ? 5 : 1000000000;
        // Rótulos embaralhados, para a raiz 1 cair em qualquer lugar.
        vector<int> rot(n), c(n);
        iota(rot.begin(), rot.end(), 0);
        shuffle(rot.begin(), rot.end(), rng);
        vector<int> inc(n, 0);  // máscara das arestas de cada vértice
        string e = to_string(n) + " " + to_string(k) + "\n";
        for (int i = 1; i < n; i++) {
            int u = rot[i], v = rot[rng() % i];
            if (u > v) swap(u, v);
            inc[u] |= 1 << (i - 1);
            inc[v] |= 1 << (i - 1);
            e += to_string(u + 1) + " " + to_string(v + 1) + "\n";
        }
        for (int& x : c) {
            x = rng() % maxc + 1;
            e += to_string(x) + " ";
        }

        int cheio = (1 << (n - 1)) - 1;
        vector<long long> dist(cheio + 1, LLONG_MAX);
        set<pair<long long, int>> fila{{0, 0}};
        dist[0] = 0;
        while (!fila.empty()) {
            auto [d, m] = *fila.begin();
            fila.erase(fila.begin());
            if (d > dist[m]) continue;
            for (int v = 0; v < n; v++)
                for (int s = inc[v]; s > 0; s = (s - 1) & inc[v])
                    if (__builtin_popcount(s) <= k && d + c[v] < dist[m | s]) {
                        dist[m | s] = d + c[v];
                        fila.insert({d + c[v], m | s});
                    }
        }
        assert(roda(e + "\n") == to_string(dist[cheio]) + "\n");
    }

    // Tamanho máximo: caminho, com pilha rasa e custos grandes.
    int n = 200000;
    string e = to_string(n) + " 1\n";
    for (int i = 1; i < n; i++)
        e += to_string(i) + " " + to_string(i + 1) + "\n";
    for (int i = 0; i < n; i++) e += "1000000000 ";
    assert(roda(e + "\n") == to_string((n - 1) * 1000000000LL) + "\n");
}
