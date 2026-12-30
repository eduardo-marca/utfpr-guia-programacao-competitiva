// Compara com uma BFS a partir de cada vértice.
#include "scripts/teste_solucao.hpp"
#include "cses-1133.cpp"
#undef main
#include "arvore-aleatoria.hpp"

int main() {
    assert(roda("5\n1 2\n1 3\n3 4\n3 5\n") == "6 9 5 8 8\n");
    mt19937 rng(1133);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 12 + 1;
        auto e = arvore_aleatoria(n, rng);
        vector<vi> adj(n + 1);
        string in = to_string(n) + "\n", esp;
        for (auto [a, b] : e) {
            adj[a].push_back(b), adj[b].push_back(a);
            in += to_string(a) + " " + to_string(b) + "\n";
        }
        for (int s = 1; s <= n; s++) {
            vi d(n + 1, -1), fila = {s};
            d[s] = 0;
            ll tot = 0;
            for (int j = 0; j < sz(fila); j++)
                for (int v : adj[fila[j]])
                    if (d[v] == -1) d[v] = d[fila[j]] + 1, fila.push_back(v), tot += d[v];
            esp += to_string(tot) + (s == n ? "\n" : " ");
        }
        assert(roda(in) == esp);
    }
}
