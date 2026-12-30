// DFS e aplicações, em grafo com vértices 0..n-1. Tudo O(n + m).

// (1) Componentes conexas (grafo não dirigido) e tempos de entrada/saída.
struct DFS {
    const vector<vi>& adj;
    vi comp, tin, tout;
    int t = 0, ncomp = 0;
    DFS(const vector<vi>& adj) : adj(adj), comp(sz(adj), -1),
                                 tin(sz(adj)), tout(sz(adj)) {
        for (int v = 0; v < sz(adj); v++)
            if (comp[v] == -1) dfs(v), ncomp++;
    }
    void dfs(int u) {
        comp[u] = ncomp, tin[u] = t++;
        for (int v : adj[u])
            if (comp[v] == -1) dfs(v);
        tout[u] = t++;
    }
};

// (2) DFS iterativa (pilha explícita): ordem de visita a partir de s.
//     Útil quando a recursão seria profunda demais.
vi dfs_iterativa(const vector<vi>& adj, int s) {
    vector<bool> vis(sz(adj), false);
    vi ordem, st = {s};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        if (vis[u]) continue;
        vis[u] = true, ordem.push_back(u);
        for (int i = sz(adj[u]) - 1; i >= 0; i--)  // mesma ordem da recursiva
            if (!vis[adj[u][i]]) st.push_back(adj[u][i]);
    }
    return ordem;
}

// (3) Bipartição (grafo não dirigido): cor 0/1 em cada vértice, ou
//     vetor vazio se existe ciclo ímpar.
vi bipartido(const vector<vi>& adj) {
    int n = sz(adj);
    vi cor(n, -1);
    for (int s = 0; s < n; s++) {
        if (cor[s] != -1) continue;
        cor[s] = 0;
        vi st = {s};
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : adj[u]) {
                if (cor[v] == -1) cor[v] = cor[u] ^ 1, st.push_back(v);
                else if (cor[v] == cor[u]) return {};   // aresta "proibida"
            }
        }
    }
    return cor;
}

// (4) Ciclo em grafo DIRIGIDO: cores 0 = não visitado, 1 = na pilha da
//     recursão, 2 = terminado. Uma aresta para um vértice de cor 1 fecha
//     um ciclo.
bool tem_ciclo_dfs(const vector<vi>& adj, int u, vi& cor) {
    cor[u] = 1;
    for (int v : adj[u]) {
        if (cor[v] == 1) return true;
        if (cor[v] == 0 && tem_ciclo_dfs(adj, v, cor)) return true;
    }
    cor[u] = 2;
    return false;
}
bool tem_ciclo(const vector<vi>& adj) {
    vi cor(sz(adj), 0);
    for (int v = 0; v < sz(adj); v++)
        if (cor[v] == 0 && tem_ciclo_dfs(adj, v, cor)) return true;
    return false;
}
