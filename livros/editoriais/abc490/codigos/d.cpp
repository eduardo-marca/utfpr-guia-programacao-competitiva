#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, y;
    cin >> n >> m >> y;
    vector<int> preco(8);
    for (int& p : preco) cin >> p;
    vector<vector<pair<int, int>>> adj(n);  // (vizinho, cor)
    for (int i = 0; i < m; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        u--, v--, c--;
        adj[u].push_back({v, c});
        adj[v].push_back({u, c});
    }

    int melhor = INT_MAX;
    // O bit c de "comprados" diz se temos o adesivo da cor c.
    for (int comprados = 0; comprados < 1 << 8; comprados++) {
        int custo = 0;
        for (int c = 0; c < 8; c++)
            if (comprados >> c & 1) custo += preco[c];
        if (custo > y) continue;

        // BFS só pelas passagens das cores compradas.
        vector<int> dist(n, -1);
        queue<int> fila;
        dist[0] = 0;
        fila.push(0);
        while (!fila.empty()) {
            int u = fila.front();
            fila.pop();
            for (auto [v, c] : adj[u]) {
                if (!(comprados >> c & 1) || dist[v] != -1) continue;
                dist[v] = dist[u] + 1;
                fila.push(v);
            }
        }
        if (dist[n - 1] != -1) melhor = min(melhor, dist[n - 1]);
    }
    cout << (melhor == INT_MAX ? -1 : melhor) << '\n';
}
