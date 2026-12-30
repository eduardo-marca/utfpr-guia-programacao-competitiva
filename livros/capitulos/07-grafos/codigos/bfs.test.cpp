#include "bfs.cpp"
#include "bfs-grid.cpp"
#include "bfs01.cpp"
// referência: Floyd com pesos inteiros pequenos
vector<vll> todos_pares(int n, const vector<vector<pii>>& adj) {
    const ll INF = LLONG_MAX / 4;
    vector<vll> d(n, vll(n, INF));
    for (int i = 0; i < n; i++) d[i][i] = 0;
    for (int u = 0; u < n; u++) for (auto [v, w] : adj[u]) d[u][v] = min(d[u][v], (ll)w);
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    return d;
}
int main() {
    mt19937 rng(83);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 9, m = rng() % 20;
        vector<vi> adj(n);
        vector<vector<pii>> adjw(n), adj01(n);
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n, w = rng() % 2;
            adj[u].push_back(v), adjw[u].push_back({v, 1}), adj01[u].push_back({v, w});
        }
        auto d1 = todos_pares(n, adjw), d01 = todos_pares(n, adj01);
        int s = rng() % n, s2 = rng() % n;
        BFS b(adj, {s, s2});
        BFS b1(adj, {s});
        vll z = bfs01(adj01, s);
        for (int v = 0; v < n; v++) {
            ll e = min(d1[s][v], d1[s2][v]);
            assert(b.dist[v] == (e >= LLONG_MAX / 4 ? -1 : e));
            assert(z[v] == (d01[s][v] >= LLONG_MAX / 4 ? LLONG_MAX : d01[s][v]));
            vi c = b1.caminho(v);
            if (b1.dist[v] == -1) assert(c.empty());
            else {
                assert(sz(c) == b1.dist[v] + 1 && c[0] == s && c.back() == v);
                for (int i = 0; i + 1 < sz(c); i++)
                    assert(count(all(adj[c[i]]), c[i + 1]));
            }
        }
    }
    vector<string> g = {"..#", ".##", "..."};
    auto d = bfs_grid(g, 0, 0);
    assert(d[2][2] == 4 && d[0][2] == -1 && d[0][1] == 1);
}
