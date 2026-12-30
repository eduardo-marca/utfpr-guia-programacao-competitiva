// Final 2023 M (Meeting Point): Dijkstra a partir de P e, em ordem de
// distância, quem é alcançado por um caminho mínimo sem passar por G.
// O((N + M) log N).
// Cole aqui o Dijkstra do capítulo de grafos
#include "capitulos/07-grafos/codigos/dijkstra.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, p, g;
    cin >> n >> m >> p >> g;
    p--, g--;
    vector<vector<pair<int, ll>>> adj(n);
    while (m--) {
        int u, v, d;
        cin >> u >> v >> d;
        u--, v--;
        adj[u].push_back({v, d}), adj[v].push_back({u, d});
    }
    vll dist = dijkstra(adj, p).first;
    vi ordem(n);
    iota(all(ordem), 0);
    sort(all(ordem), [&](int a, int b) { return dist[a] < dist[b]; });
    vector<bool> evita(n, false);         // há caminho mínimo sem G
    evita[p] = true;
    for (int u : ordem) {
        if (!evita[u]) continue;
        for (auto [v, d] : adj[u])
            if (v != g && dist[u] + d == dist[v]) evita[v] = true;
    }
    bool achou = false;
    for (int v = 0; v < n; v++)
        if (dist[v] == 2 * dist[g] && !evita[v])
            cout << (achou ? " " : "") << v + 1, achou = true;
    cout << (achou ? "\n" : "*\n");
}
