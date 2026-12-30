// Casos do texto (o hash é testado na apostila contra permutações).
#include "scripts/teste_solucao.hpp"
#include "cses-1701.cpp"
#undef main

int main() {
    // mesmos graus (3, 2, 2, 1, 1, 1), árvores diferentes
    string a = "1 2\n1 3\n1 4\n4 5\n5 6\n", b = "1 2\n1 3\n3 4\n1 5\n5 6\n";
    assert(roda("2\n6\n" + a + b + "6\n" + a + a) == "NO\nYES\n");
    // estrela e caminho
    assert(roda("1\n4\n1 2\n1 3\n1 4\n1 2\n2 3\n3 4\n") == "NO\n");
    // hash fraco (tamanho e soma dos filhos) confundiria estas duas
    auto g = [](vector<pii> e) {
        vector<vi> adj(sz(e) + 1);
        for (auto [u, v] : e) adj[u].push_back(v), adj[v].push_back(u);
        return adj;
    };
    auto A = g({{0, 1}, {0, 2}, {1, 3}, {1, 4}, {1, 5}, {2, 6}});
    auto B = g({{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {2, 6}});
    function<int(const vector<vi>&, int, int)> fraco =
        [&](const vector<vi>& adj, int v, int p) {
            int s = 1;
            for (int u : adj[v])
                if (u != p) s += 2 * fraco(adj, u, v);
            return s;
        };
    assert(fraco(A, 0, -1) == fraco(B, 0, -1));
    assert(hash_raiz(A, 0)[0] != hash_raiz(B, 0)[0]);
}
