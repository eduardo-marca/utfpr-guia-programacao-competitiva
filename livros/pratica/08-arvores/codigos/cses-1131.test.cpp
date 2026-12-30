// Compara com o máximo das BFS a partir de todos os vértices.
#include "scripts/teste_solucao.hpp"
#include "cses-1131.cpp"
#undef main
#include "arvore-aleatoria.hpp"

int main() {
    assert(roda("5\n1 2\n1 3\n3 4\n3 5\n") == "3\n");
    assert(roda("1\n") == "0\n");
    mt19937 rng(1131);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 14 + 1;
        auto e = arvore_aleatoria(n, rng);
        vector<vi> adj(n);
        string in = to_string(n) + "\n";
        for (auto [a, b] : e) {
            adj[a - 1].push_back(b - 1), adj[b - 1].push_back(a - 1);
            in += to_string(a) + " " + to_string(b) + "\n";
        }
        int best = 0;
        for (int s = 0; s < n; s++) {
            vi d = distancias(adj, s);
            best = max(best, *max_element(all(d)));
        }
        assert(roda(in) == to_string(best) + "\n");
    }
}
