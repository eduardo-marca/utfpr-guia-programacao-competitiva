// Prim: custo da árvore geradora mínima de um grafo CONEXO, a partir do
// vértice 0. adj[u] = lista de {v, peso}. O((n + m) log n).
ll prim(const vector<vector<pair<int, ll>>>& adj) {
    int n = sz(adj);
    vector<bool> na_arvore(n, false);
    priority_queue<pll, vector<pll>, greater<pll>> pq;  // {peso, vértice}
    pq.push({0, 0});
    ll custo = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();
        if (na_arvore[u]) continue;
        na_arvore[u] = true, custo += w;    // aresta mais leve que sai da árvore
        for (auto [v, p] : adj[u])
            if (!na_arvore[v]) pq.push({p, v});
    }
    return custo;
}
