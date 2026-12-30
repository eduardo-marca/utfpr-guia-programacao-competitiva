// Euler tour (linearização): numera os vértices em pré-ordem de uma DFS
// (iterativa). A subárvore de v ocupa exatamente as posições
// [tin[v], tout[v]) do vetor linearizado. O(n).
// u é ancestral de v (ou u == v) <=> tin[u] <= tin[v] < tout[u].
struct EulerTour {
    vi tin, tout, ordem;                        // ordem[tin[v]] = v
    EulerTour(const vector<vi>& adj, int r = 0)
        : tin(sz(adj)), tout(sz(adj)) {
        vi pai(sz(adj), -1), pos(sz(adj), 0), st = {r};
        tin[r] = 0, ordem.push_back(r);
        while (!st.empty()) {
            int u = st.back();
            if (pos[u] == sz(adj[u])) {         // terminou u
                tout[u] = sz(ordem), st.pop_back();
                continue;
            }
            int v = adj[u][pos[u]++];
            if (v == pai[u]) continue;
            pai[v] = u, tin[v] = sz(ordem), ordem.push_back(v), st.push_back(v);
        }
    }
    bool ancestral(int u, int v) { return tin[u] <= tin[v] && tin[v] < tout[u]; }
};
