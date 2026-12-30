// Emparelhamento bipartido máximo (Kuhn): para cada vértice da esquerda,
// procura um caminho aumentante com DFS. O(V E).
// Esquerda 0..nl-1, direita 0..nr-1; adj[u] = vizinhos de u na direita.
// par_dir[v] = vértice da esquerda emparelhado com v (ou -1).
struct Kuhn {
    int nl, nr;
    const vector<vi>& adj;
    vi par_dir, par_esq;
    vector<bool> vis;
    Kuhn(int nl, int nr, const vector<vi>& adj)
        : nl(nl), nr(nr), adj(adj), par_dir(nr, -1), par_esq(nl, -1) {}
    bool tenta(int u) {
        for (int v : adj[u]) {
            if (vis[v]) continue;
            vis[v] = true;
            if (par_dir[v] == -1 || tenta(par_dir[v])) {   // v livre ou
                par_dir[v] = u, par_esq[u] = v;             // realocável
                return true;
            }
        }
        return false;
    }
    int resolve() {
        int r = 0;
        for (int u = 0; u < nl; u++) {
            vis.assign(nr, false);
            if (tenta(u)) r++;
        }
        return r;
    }
};
