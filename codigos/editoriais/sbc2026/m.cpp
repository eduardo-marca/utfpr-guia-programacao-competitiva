#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;

// SBC 2026 M (Micro-ondas): Dijkstra com o estado (ponto, quantos links de
// micro-ondas já usados). O(K (N + M) log(KN)).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    struct Aresta { int v; ll f, w; };
    vector<vector<Aresta>> adj(n);
    while (m--) {
        int a, b;
        ll f, w;
        cin >> a >> b >> f >> w;
        a--, b--;
        adj[a].push_back({b, f, w});
        adj[b].push_back({a, f, w});
    }
    const ll INF = 4e18;
    int c = k + 1;                                 // estado = v * c + usados
    vll dist((ll)n * c, INF);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    auto tenta = [&](ll d, int est) {
        if (d < dist[est]) dist[est] = d, pq.push({d, est});
    };
    tenta(0, 0);
    while (!pq.empty()) {
        auto [d, est] = pq.top();
        pq.pop();
        if (d > dist[est]) continue;
        int u = est / c, j = est % c;
        for (auto& [v, f, w] : adj[u]) {
            tenta(d + f, v * c + j);
            if (w != -1 && j < k) tenta(d + w, v * c + j + 1);
        }
    }
    cout << *min_element(dist.end() - c, dist.end()) << '\n';
}
