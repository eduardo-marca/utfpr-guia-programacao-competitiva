#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t;
    cin >> n >> m >> s >> t;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    // BFS 0-1: custo 0 para o menor vizinho e 1 para os outros.
    const int INF = INT_MAX;
    vector<int> dist(n + 1, INF);
    deque<pair<int, int>> fila;  // (distância, planeta)
    dist[s] = 0;
    fila.push_back({0, s});
    while (!fila.empty()) {
        auto [d, u] = fila.front();
        fila.pop_front();
        if (d > dist[u] || adj[u].empty()) continue;
        int menor = *min_element(adj[u].begin(), adj[u].end());
        for (int v : adj[u]) {
            int custo = (v == menor ? 0 : 1);
            if (d + custo >= dist[v]) continue;
            dist[v] = d + custo;
            if (custo == 0) fila.push_front({dist[v], v});
            else fila.push_back({dist[v], v});
        }
    }
    cout << (dist[t] == INF ? -1 : dist[t]) << '\n';
}
