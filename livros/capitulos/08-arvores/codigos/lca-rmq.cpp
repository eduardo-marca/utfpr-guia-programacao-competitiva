// LCA em O(1) por consulta: Euler tour completo (o vértice é anotado ao
// entrar e após cada filho) + sparse table de mínimo por profundidade.
// Pré-processamento O(n log n). Recursivo (profundidade até n).
struct LCARMQ {
    vi prim, prof, tour;        // prim[v]: primeira posição de v no tour
    vector<vi> st;              // st[k][i]: vértice mais raso em tour[i, i+2^k)
    LCARMQ(const vector<vi>& adj, int r = 0) : prim(sz(adj)), prof(sz(adj)) {
        dfs(adj, r, -1);
        int m = sz(tour);
        st.assign(1, tour);
        for (int k = 1; (1 << k) <= m; k++) {
            st.emplace_back(m - (1 << k) + 1);
            for (int i = 0; i + (1 << k) <= m; i++)
                st[k][i] = melhor(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
        }
    }
    int melhor(int a, int b) { return prof[a] < prof[b] ? a : b; }
    void dfs(const vector<vi>& adj, int u, int p) {
        prim[u] = sz(tour), tour.push_back(u);
        for (int v : adj[u])
            if (v != p) prof[v] = prof[u] + 1, dfs(adj, v, u), tour.push_back(u);
    }
    int lca(int a, int b) {
        int l = prim[a], r = prim[b];
        if (l > r) swap(l, r);
        int k = __lg(r - l + 1);
        return melhor(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
