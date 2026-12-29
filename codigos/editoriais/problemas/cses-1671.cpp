#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);  // (destino, comprimento)
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }

    const long long INF = LLONG_MAX;
    vector<long long> dist(n + 1, INF);
    // Fila de prioridade com o menor primeiro: (distância, cidade).
    priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                   greater<>> fila;
    dist[1] = 0;
    fila.push({0, 1});
    while (!fila.empty()) {
        auto [d, u] = fila.top();
        fila.pop();
        if (d > dist[u]) continue;  // entrada antiga: já há caminho melhor
        for (auto [v, c] : adj[u]) {
            if (d + c < dist[v]) {
                dist[v] = d + c;
                fila.push({dist[v], v});
            }
        }
    }
    for (int v = 1; v <= n; v++) cout << dist[v] << ' ';
    cout << '\n';
}
