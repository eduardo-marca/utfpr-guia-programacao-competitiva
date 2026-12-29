#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);  // (destino, preço)
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }

    // dist[v][k]: menor preço para estar em v tendo usado k cupons
    const long long INF = LLONG_MAX;
    vector<array<long long, 2>> dist(n + 1, {INF, INF});
    using Estado = tuple<long long, int, int>;  // (preço, cidade, k)
    priority_queue<Estado, vector<Estado>, greater<>> fila;

    auto tenta = [&](int v, int k, long long preco) {
        if (preco < dist[v][k]) {
            dist[v][k] = preco;
            fila.push({preco, v, k});
        }
    };

    tenta(1, 0, 0);
    while (!fila.empty()) {
        auto [d, u, k] = fila.top();
        fila.pop();
        if (d > dist[u][k]) continue;
        for (auto [v, c] : adj[u]) {
            tenta(v, k, d + c);                    // paga o preço normal
            if (k == 0) tenta(v, 1, d + c / 2);    // usa o cupom neste voo
        }
    }
    cout << min(dist[n][0], dist[n][1]) << '\n';
}
