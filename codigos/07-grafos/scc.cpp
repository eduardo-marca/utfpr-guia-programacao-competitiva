// Componentes fortemente conexas (grafo dirigido, vértices 0..n-1).
// Tarjan: uma DFS; comp[v] em [0, ncomp). As componentes saem em ordem
// TOPOLÓGICA INVERSA (comp 0 é um sumidouro do grafo de condensação).
// O(n + m). Recursivo: profundidade até n.
struct SCC {
    const vector<vi>& adj;
    vi comp, tin, low, st;
    vector<bool> na_pilha;
    int t = 0, ncomp = 0;
    SCC(const vector<vi>& adj) : adj(adj), comp(sz(adj), -1),
            tin(sz(adj), -1), low(sz(adj)), na_pilha(sz(adj), false) {
        for (int v = 0; v < sz(adj); v++)
            if (tin[v] == -1) dfs(v);
    }
    void dfs(int u) {
        tin[u] = low[u] = t++;
        st.push_back(u), na_pilha[u] = true;
        for (int v : adj[u]) {
            if (tin[v] == -1) dfs(v), low[u] = min(low[u], low[v]);
            else if (na_pilha[v]) low[u] = min(low[u], tin[v]);
        }
        if (low[u] == tin[u]) {                 // u é a raiz de uma SCC
            int v;
            do {
                v = st.back(); st.pop_back();
                na_pilha[v] = false, comp[v] = ncomp;
            } while (v != u);
            ncomp++;
        }
    }
    // grafo de condensação (DAG entre componentes; pode ter arestas
    // repetidas, se importar remova com sort + unique)
    vector<vi> condensacao() {
        vector<vi> dag(ncomp);
        for (int u = 0; u < sz(adj); u++)
            for (int v : adj[u])
                if (comp[u] != comp[v]) dag[comp[u]].push_back(comp[v]);
        return dag;
    }
};

// Kosaraju: duas DFS (no grafo e no transposto). comp em ordem
// TOPOLÓGICA (comp 0 é uma fonte). Devolve {comp, ncomp}. O(n + m).
pair<vi, int> kosaraju(const vector<vi>& adj) {
    int n = sz(adj), nc = 0;
    vector<vi> radj(n);
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) radj[v].push_back(u);
    vi ordem, comp(n, -1);
    vector<bool> vis(n, false);
    function<void(int)> dfs1 = [&](int u) {
        vis[u] = true;
        for (int v : adj[u]) if (!vis[v]) dfs1(v);
        ordem.push_back(u);                     // ordem de término
    };
    function<void(int)> dfs2 = [&](int u) {
        comp[u] = nc;
        for (int v : radj[u]) if (comp[v] == -1) dfs2(v);
    };
    for (int v = 0; v < n; v++) if (!vis[v]) dfs1(v);
    for (int i = n - 1; i >= 0; i--)            // término decrescente
        if (comp[ordem[i]] == -1) dfs2(ordem[i]), nc++;
    return {comp, nc};
}
