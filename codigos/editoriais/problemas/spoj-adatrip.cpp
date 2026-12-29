#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<pair<int, int>>> adj(n);
    while (m--) {
        int a, b, l;
        cin >> a >> b >> l;
        adj[a].push_back({b, l});
        adj[b].push_back({a, l});
    }

    const int INF = 1e9, C = 11;  // estradas de 0 a 10
    vector<int> dist(n);
    while (q--) {
        int s;
        cin >> s;
        fill(dist.begin(), dist.end(), INF);
        // balde[d % 11]: cidades na fila com distância d
        vector<vector<int>> balde(C);
        dist[s] = 0;
        balde[0].push_back(s);
        int naFila = 1, longe = 0, quantas = 0;
        for (int d = 0; naFila > 0; d++) {
            auto& atual = balde[d % C];
            // o balde pode crescer durante o laço (estradas de tamanho 0)
            for (size_t i = 0; i < atual.size(); i++) {
                int u = atual[i];
                naFila--;
                if (dist[u] != d) continue;  // entrada antiga
                if (d > longe) {
                    longe = d;
                    quantas = 0;
                }
                quantas++;
                for (auto [v, l] : adj[u]) {
                    if (d + l < dist[v]) {
                        dist[v] = d + l;
                        balde[(d + l) % C].push_back(v);
                        naFila++;
                    }
                }
            }
            atual.clear();
        }
        cout << longe << ' ' << quantas << '\n';
    }
}
