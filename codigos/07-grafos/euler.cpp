// Caminho/circuito euleriano (usa cada aresta exatamente uma vez) com o
// algoritmo de Hierholzer (iterativo). O(n + m).
// Devolve a sequência de vértices (m + 1 vértices) começando em s, ou
// vetor vazio se não existe caminho euleriano que comece em s.
// Grafo não dirigido: arestas {u, v}.
vi euler_nao_dirigido(int n, const vector<pii>& arestas, int s) {
    int m = sz(arestas);
    vector<vector<pii>> adj(n);
    for (int i = 0; i < m; i++) {
        auto [u, v] = arestas[i];
        adj[u].push_back({v, i}), adj[v].push_back({u, i});
    }
    vector<bool> usada(m, false);
    vi pos(n, 0), caminho, st = {s};
    while (!st.empty()) {
        int u = st.back();
        while (pos[u] < sz(adj[u]) && usada[adj[u][pos[u]].second]) pos[u]++;
        if (pos[u] == sz(adj[u])) {                 // sem arestas: fecha
            caminho.push_back(u), st.pop_back();
        } else {
            auto [v, id] = adj[u][pos[u]];
            usada[id] = true, st.push_back(v);
        }
    }
    // falha se sobrou aresta (desconexo) ou se o grau não permite
    if (sz(caminho) != m + 1) return {};
    reverse(all(caminho));
    vi grau(n, 0);
    for (auto [u, v] : arestas) grau[u]++, grau[v]++;
    int impares = 0;
    for (int v = 0; v < n; v++) impares += grau[v] % 2;
    if (impares > 2 || (impares == 2 && grau[s] % 2 == 0)) return {};
    return caminho;
}

// Grafo dirigido: arestas u -> v.
vi euler_dirigido(int n, const vector<pii>& arestas, int s) {
    int m = sz(arestas);
    vector<vi> adj(n);
    vi saldo(n, 0);                                 // saída - entrada
    for (auto [u, v] : arestas) adj[u].push_back(v), saldo[u]++, saldo[v]--;
    for (int v = 0; v < n; v++) {
        if (v == s && saldo[v] != 0 && saldo[v] != 1) return {};
        if (v != s && saldo[v] != 0 && saldo[v] != -1) return {};
    }
    vi pos(n, 0), caminho, st = {s};
    while (!st.empty()) {
        int u = st.back();
        if (pos[u] == sz(adj[u])) caminho.push_back(u), st.pop_back();
        else st.push_back(adj[u][pos[u]++]);
    }
    if (sz(caminho) != m + 1) return {};
    reverse(all(caminho));
    return caminho;
}
