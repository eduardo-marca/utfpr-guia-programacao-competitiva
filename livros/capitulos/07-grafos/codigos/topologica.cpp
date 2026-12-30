// Ordenação topológica de um grafo DIRIGIDO (vértices 0..n-1). O(n + m).

// (1) Algoritmo de Kahn: remove repetidamente vértices sem arestas de
//     entrada. Devolve vetor vazio se o grafo tem ciclo.
vi kahn(const vector<vi>& adj) {
    int n = sz(adj);
    vi grau(n, 0), ordem;
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) grau[v]++;
    queue<int> q;
    for (int v = 0; v < n; v++)
        if (grau[v] == 0) q.push(v);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ordem.push_back(u);
        for (int v : adj[u])
            if (--grau[v] == 0) q.push(v);
    }
    if (sz(ordem) < n) return {};       // sobrou um ciclo
    return ordem;
}

// (2) Via DFS: ordem decrescente de término. Supõe que o grafo é um DAG.
void topo_dfs(const vector<vi>& adj, int u, vector<bool>& vis, vi& ordem) {
    vis[u] = true;
    for (int v : adj[u])
        if (!vis[v]) topo_dfs(adj, v, vis, ordem);
    ordem.push_back(u);                 // u termina depois dos sucessores
}
vi topologica_dfs(const vector<vi>& adj) {
    vector<bool> vis(sz(adj), false);
    vi ordem;
    for (int v = 0; v < sz(adj); v++)
        if (!vis[v]) topo_dfs(adj, v, vis, ordem);
    reverse(all(ordem));
    return ordem;
}

// (3) DP em DAG: maior número de arestas de um caminho que termina em cada
//     vértice e número de caminhos de s até cada vértice (mod p).
//     Processa os vértices na ordem topológica.
pair<vi, vll> dp_dag(const vector<vi>& adj, int s, ll p) {
    vi ordem = kahn(adj), maior(sz(adj), 0);
    vll cnt(sz(adj), 0);
    cnt[s] = 1;
    for (int u : ordem)
        for (int v : adj[u]) {
            maior[v] = max(maior[v], maior[u] + 1);
            cnt[v] = (cnt[v] + cnt[u]) % p;
        }
    return {maior, cnt};
}
