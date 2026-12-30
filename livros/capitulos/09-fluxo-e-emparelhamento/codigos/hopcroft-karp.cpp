// Emparelhamento bipartido máximo (Hopcroft-Karp): em cada fase, BFS a
// partir dos livres da esquerda calcula camadas e DFS aumenta por um
// conjunto maximal de caminhos mínimos disjuntos. O(E sqrt V).
// Esquerda 0..nl-1, direita 0..nr-1; adj[u] = vizinhos na direita.
struct HopcroftKarp {
    int nl, nr;
    const vector<vi>& adj;
    vi par_esq, par_dir, dist;
    HopcroftKarp(int nl, int nr, const vector<vi>& adj)
        : nl(nl), nr(nr), adj(adj), par_esq(nl, -1), par_dir(nr, -1), dist(nl) {}
    bool bfs() {
        vi fila;
        for (int u = 0; u < nl; u++)
            if (par_esq[u] == -1) dist[u] = 0, fila.push_back(u);
            else dist[u] = -1;
        bool achou = false;
        for (int i = 0; i < sz(fila); i++) {
            int u = fila[i];
            for (int v : adj[u]) {
                int w = par_dir[v];
                if (w == -1) achou = true;      // caminho até um livre
                else if (dist[w] == -1) dist[w] = dist[u] + 1, fila.push_back(w);
            }
        }
        return achou;
    }
    bool dfs(int u) {
        for (int v : adj[u]) {
            int w = par_dir[v];
            if (w == -1 || (dist[w] == dist[u] + 1 && dfs(w))) {
                par_esq[u] = v, par_dir[v] = u;
                return true;
            }
        }
        dist[u] = -1;                           // beco sem saída nesta fase
        return false;
    }
    int resolve() {
        int r = 0;
        while (bfs())
            for (int u = 0; u < nl; u++)
                if (par_esq[u] == -1 && dfs(u)) r++;
        return r;
    }
};
