#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long INF = LLONG_MAX;
    int c, v;
    while (cin >> c >> v) {  // vários casos, até o fim da entrada
        vector<vector<pair<int, int>>> adj(c + 1);
        while (v--) {
            int a, b, g;
            cin >> a >> b >> g;
            adj[a].push_back({b, g});
            adj[b].push_back({a, g});
        }

        // dist[u][p]: menor custo até u tendo pago p pedágios (mod 2)
        vector<array<long long, 2>> dist(c + 1, {INF, INF});
        priority_queue<tuple<long long, int, int>,
                       vector<tuple<long long, int, int>>, greater<>> fila;
        dist[1][0] = 0;
        fila.push({0, 1, 0});
        while (!fila.empty()) {
            auto [d, u, p] = fila.top();
            fila.pop();
            if (d > dist[u][p]) continue;  // entrada antiga
            for (auto [w, g] : adj[u])
                if (d + g < dist[w][1 - p]) {  // mais um pedágio: troca p
                    dist[w][1 - p] = d + g;
                    fila.push({d + g, w, 1 - p});
                }
        }
        cout << (dist[c][0] == INF ? -1 : dist[c][0]) << '\n';
    }
}
