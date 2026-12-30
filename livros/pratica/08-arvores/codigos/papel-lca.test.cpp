// Confere o exercício de papel "papel-lca".
// Cole aqui o LCA da apostila (lca.cpp):
#include "capitulos/08-arvores/codigos/lca.cpp"

int main() {
    vector<pii> e = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {3, 6}, {6, 7}, {6, 8}};
    vector<vi> adj(8);
    for (auto [a, b] : e) adj[a - 1].push_back(b - 1), adj[b - 1].push_back(a - 1);
    LCA L(adj, 0);
    // (a) up[0], up[1] e up[2] de 7: 6, 3 e 1 (subir 4 passa da raiz)
    assert(L.up[0][6] == 5 && L.up[1][6] == 2 && L.up[2][6] == 0);
    assert(L.kth(6, 1) == 5 && L.kth(6, 2) == 2 && L.kth(6, 3) == 0);
    // (b) lca(4, 5) = 2; lca(4, 8) = 1; lca(7, 8) = 6; lca(3, 7) = 3
    assert(L.lca(3, 4) == 1 && L.lca(3, 7) == 0 && L.lca(6, 7) == 5);
    assert(L.lca(2, 6) == 2);
    // (c) dist(4, 8) = 2 + 3 = 5; dist(7, 8) = 2
    assert(L.dist(3, 7) == 5 && L.dist(6, 7) == 2);
}
