// CSES 1136 (Counting Paths): m caminhos a-b numa árvore; para cada
// vértice, quantos caminhos passam por ele. Diferenças na árvore:
// +1 em a e em b, -1 no lca e no pai do lca; a resposta de v é a soma
// da subárvore de v. O((n + m) log n).
// Cole aqui o LCA da apostila (lca.cpp):
#include "capitulos/08-arvores/codigos/lca.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vi> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    LCA L(adj, 0);
    vll c(n, 0);
    while (m--) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        int l = L.lca(a, b);
        c[a]++, c[b]++, c[l]--;
        if (l != 0) c[L.up[0][l]]--;        // a raiz não tem pai
    }
    // soma das subárvores: vértices em ordem decrescente de profundidade
    vi ordem(n);
    iota(all(ordem), 0);
    sort(all(ordem), [&](int u, int v) { return L.prof[u] > L.prof[v]; });
    for (int v : ordem)
        if (v != 0) c[L.up[0][v]] += c[v];
    for (int v = 0; v < n; v++) cout << c[v] << " \n"[v == n - 1];
}
