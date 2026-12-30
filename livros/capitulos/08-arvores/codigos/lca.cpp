// LCA (menor ancestral comum) com binary lifting. Árvore 0..n-1 com raiz
// r. up[j][v] = ancestral 2^j de v (a raiz é pai de si mesma).
// Pré-processamento O(n log n); kth, lca e dist em O(log n).
struct LCA {
    int LOG = 1;
    vi prof;
    vector<vi> up;
    LCA(const vector<vi>& adj, int r = 0) : prof(sz(adj), 0) {
        int n = sz(adj);
        while ((1 << LOG) < n) LOG++;
        up.assign(LOG, vi(n, r));
        vi fila = {r};
        vector<bool> vis(n, false);
        vis[r] = true;
        for (int i = 0; i < sz(fila); i++)      // BFS: pais e profundidades
            for (int v : adj[fila[i]])
                if (!vis[v]) {
                    vis[v] = true, up[0][v] = fila[i];
                    prof[v] = prof[fila[i]] + 1, fila.push_back(v);
                }
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++) up[j][v] = up[j - 1][up[j - 1][v]];
    }
    int kth(int v, int k) {                     // k-ésimo ancestral (k <= prof)
        for (int j = 0; j < LOG; j++)
            if (k >> j & 1) v = up[j][v];
        return v;
    }
    int lca(int a, int b) {
        if (prof[a] < prof[b]) swap(a, b);
        a = kth(a, prof[a] - prof[b]);          // iguala as profundidades
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; j--)      // sobe enquanto diferentes
            if (up[j][a] != up[j][b]) a = up[j][a], b = up[j][b];
        return up[0][a];
    }
    int dist(int a, int b) { return prof[a] + prof[b] - 2 * prof[lca(a, b)]; }
};
