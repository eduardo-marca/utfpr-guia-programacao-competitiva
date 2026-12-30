// Segunda melhor árvore geradora mínima (custo estritamente maior ou
// igual: a menor entre as árvores diferentes da AGM escolhida).
// Para cada aresta (u, v, w) fora da AGM, colocá-la e tirar a maior
// aresta do caminho u-v na AGM custa AGM + w - maior(u, v).
// O(m log n). Devolve -1 se não existe (grafo desconexo ou é a única
// árvore). arestas = {w, u, v}. Requer o LCAPeso (lca-peso.cpp).
#include "lca-peso.cpp"

ll segunda_agm(int n, vector<tuple<ll, int, int>> arestas) {
    sort(all(arestas));
    vi pai(n);
    iota(all(pai), 0);
    function<int(int)> find = [&](int x) {
        return pai[x] == x ? x : pai[x] = find(pai[x]);
    };
    vector<vector<pair<int, ll>>> adj(n);
    vector<bool> na_agm(sz(arestas), false);
    ll agm = 0;
    int usadas = 0;
    for (int i = 0; i < sz(arestas); i++) {     // Kruskal
        auto [w, u, v] = arestas[i];
        if (find(u) == find(v)) continue;
        pai[find(u)] = find(v), agm += w, usadas++, na_agm[i] = true;
        adj[u].push_back({v, w}), adj[v].push_back({u, w});
    }
    if (usadas != n - 1) return -1;
    LCAPeso L(adj);
    ll best = LLONG_MAX;
    for (int i = 0; i < sz(arestas); i++) {
        auto [w, u, v] = arestas[i];
        if (na_agm[i] || u == v) continue;
        best = min(best, agm + w - L.maior(u, v));
    }
    return best == LLONG_MAX ? -1 : best;
}
