// CSES 1202 (Investigation): sobre as rotas de menor preço de 1 a n:
// o preço, quantas são (mod 1e9+7), o menor e o maior número de voos.
// Dijkstra que, ao fechar cada vértice na ordem da distância, propaga
// as três informações pelas arestas que estão em algum caminho mínimo.
// O((n + m) log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll MOD = 1e9 + 7, INF = LLONG_MAX;
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, ll>>> adj(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        adj[a - 1].push_back({b - 1, c});
    }
    vll dist(n, INF), cnt(n, 0);
    vi mn(n, INT_MAX), mx(n, 0);   // menor e maior número de voos
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    dist[0] = 0, cnt[0] = 1, mn[0] = 0, pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            ll nd = d + w;
            if (nd < dist[v]) {          // caminho melhor: recomeça v
                dist[v] = nd, cnt[v] = cnt[u];
                mn[v] = mn[u] + 1, mx[v] = mx[u] + 1;
                pq.push({nd, v});
            } else if (nd == dist[v]) {  // outro caminho mínimo
                cnt[v] = (cnt[v] + cnt[u]) % MOD;
                mn[v] = min(mn[v], mn[u] + 1);
                mx[v] = max(mx[v], mx[u] + 1);
            }
        }
    }
    cout << dist[n - 1] << ' ' << cnt[n - 1] << ' ' << mn[n - 1] << ' '
         << mx[n - 1] << '\n';
}
