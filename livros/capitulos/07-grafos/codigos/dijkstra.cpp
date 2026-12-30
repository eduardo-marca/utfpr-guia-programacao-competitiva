// Dijkstra: menores distâncias a partir de s, com pesos NÃO negativos.
// adj[u] = lista de {v, peso}. O((n + m) log n).
// dist = INF se inalcançável; pai[v] permite refazer o caminho.
const ll INF = LLONG_MAX;

pair<vll, vi> dijkstra(const vector<vector<pair<int, ll>>>& adj, int s) {
    int n = sz(adj);
    vll dist(n, INF);
    vi pai(n, -1);
    priority_queue<pll, vector<pll>, greater<pll>> pq;  // {dist, vértice}
    dist[s] = 0, pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;      // entrada velha: u já foi fechado
        for (auto [v, w] : adj[u])
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w, pai[v] = u;
                pq.push({dist[v], v});
            }
    }
    return {dist, pai};
}

vi refaz_caminho(const vi& pai, int t) {    // s -> t, a partir de pai
    vi c;
    for (int v = t; v != -1; v = pai[v]) c.push_back(v);
    reverse(all(c));
    return c;
}
