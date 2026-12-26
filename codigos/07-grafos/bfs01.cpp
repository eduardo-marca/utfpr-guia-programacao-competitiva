// BFS 0-1: menores distâncias com pesos 0 ou 1. O(n + m).
// Arestas de peso 0 entram na FRENTE do deque; de peso 1, no fim.
// adj[u] = lista de {v, peso}. dist = INF se inalcançável.
vll bfs01(const vector<vector<pii>>& adj, int s) {
    const ll INF = LLONG_MAX;
    vll dist(sz(adj), INF);
    deque<int> dq;
    dist[s] = 0, dq.push_back(s);
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for (auto [v, w] : adj[u])
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
    }
    return dist;
}
