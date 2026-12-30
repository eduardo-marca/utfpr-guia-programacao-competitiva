// Compara com percorrer cada caminho vértice a vértice.
#include "scripts/teste_solucao.hpp"
#include "cses-1136.cpp"
#undef main
#include "arvore-aleatoria.hpp"

int main() {
    assert(roda("5 3\n1 2\n1 3\n3 4\n3 5\n1 3\n2 5\n1 4\n") == "3 1 3 1 1\n");
    mt19937 rng(1136);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 10 + 1, m = rng() % 6 + 1;
        auto e = arvore_aleatoria(n, rng);
        vector<vi> adj(n + 1);
        string in = to_string(n) + " " + to_string(m) + "\n";
        for (auto [a, b] : e) {
            adj[a].push_back(b), adj[b].push_back(a);
            in += to_string(a) + " " + to_string(b) + "\n";
        }
        vi cnt(n + 1, 0);
        for (int i = 0; i < m; i++) {
            int a = rng() % n + 1, b = rng() % n + 1;
            in += to_string(a) + " " + to_string(b) + "\n";
            vi pai(n + 1, 0), fila = {a};          // BFS a partir de a
            pai[a] = a;
            for (int j = 0; j < sz(fila); j++)
                for (int v : adj[fila[j]])
                    if (!pai[v]) pai[v] = fila[j], fila.push_back(v);
            for (int v = b; ; v = pai[v]) {
                cnt[v]++;
                if (v == a) break;
            }
        }
        string esp;
        for (int v = 1; v <= n; v++) esp += to_string(cnt[v]) + (v == n ? "\n" : " ");
        assert(roda(in) == esp);
    }
}
