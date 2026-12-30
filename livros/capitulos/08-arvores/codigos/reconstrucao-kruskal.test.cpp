// Compara com BFS usando só as arestas de peso <= W.
#include "reconstrucao-kruskal.cpp"

int main() {
    mt19937 rng(8);
    for (int t = 0; t < 1500; t++) {
        int n = rng() % 9 + 1, m = rng() % 13;
        vector<tuple<ll, int, int>> ar;
        for (int i = 0; i < m; i++)
            ar.push_back({(int)(rng() % 8) - 2, rng() % n, rng() % n});
        ReconstrucaoKruskal K(n, ar);
        vector<vll> g(n, vll(n, LLONG_MAX));
        for (ll W = -3; W <= 6; W++)
            for (int s = 0; s < n; s++) {
                vi vis(n, 0), f = {s};
                vis[s] = 1;
                for (int i = 0; i < sz(f); i++)
                    for (auto [w, a, b] : ar) {
                        if (w > W) continue;
                        if (a == f[i] && !vis[b]) vis[b] = 1, f.push_back(b);
                        if (b == f[i] && !vis[a]) vis[a] = 1, f.push_back(a);
                    }
                for (int v : f) g[s][v] = min(g[s][v], W);
                auto [l, r] = K.componente(s, W);
                vi c(K.folhas.begin() + l, K.folhas.begin() + r);
                sort(all(c)), sort(all(f));
                assert(c == f);
            }
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (u != v) assert(K.gargalo(u, v) == g[u][v]);
    }
    // figura do texto (grafo da figura de exemplo do Capítulo 7)
    ReconstrucaoKruskal K(5, {{4, 0, 1}, {1, 0, 2}, {2, 1, 2}, {5, 1, 3},
                              {8, 2, 3}, {3, 3, 4}});
    assert(K.N == 9 && K.gargalo(0, 1) == 2 && K.gargalo(0, 4) == 5);
    assert(K.peso[5] == 1 && K.peso[6] == 2 && K.peso[7] == 3 && K.peso[8] == 5);
    auto [l, r] = K.componente(1, 4);
    assert(r - l == 3 && K.componente(3, 4).second - K.componente(3, 4).first == 2);
}
