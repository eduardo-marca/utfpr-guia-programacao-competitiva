// Compara com juntar num set as cores de cada subárvore (DFS por vértice).
#include "scripts/teste_solucao.hpp"
#include "cses-1139.cpp"
#undef main
#include "arvore-aleatoria.hpp"

int main() {
    assert(roda("5\n2 3 2 2 1\n1 2\n1 3\n3 4\n3 5\n") == "3 1 2 1 1\n");
    mt19937 rng(1139);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 12 + 1;
        auto e = arvore_aleatoria(n, rng);
        vector<vi> adj(n + 1);
        vi cor(n + 1);
        string in = to_string(n) + "\n";
        for (int v = 1; v <= n; v++)
            cor[v] = rng() % 4 + 1, in += to_string(cor[v]) + " ";
        in += "\n";
        for (auto [a, b] : e) {
            adj[a].push_back(b), adj[b].push_back(a);
            in += to_string(a) + " " + to_string(b) + "\n";
        }
        vi pai(n + 1, 0), fila = {1};
        pai[1] = -1;
        for (int j = 0; j < sz(fila); j++)
            for (int v : adj[fila[j]])
                if (v != pai[fila[j]]) pai[v] = fila[j], fila.push_back(v);
        vector<set<int>> s(n + 1);
        for (int v = 1; v <= n; v++)        // cada cor sobe até a raiz
            for (int u = v; u != -1; u = pai[u]) s[u].insert(cor[v]);
        string esp;
        for (int v = 1; v <= n; v++)
            esp += to_string(s[v].size()) + (v == n ? "\n" : " ");
        assert(roda(in) == esp);
    }
}
