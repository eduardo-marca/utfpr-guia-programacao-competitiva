#include "dijkstra.cpp"
#include "dijkstra-variacoes.cpp"
int main() {
    mt19937 rng(97);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 8, m = rng() % 20;
        vector<vector<pair<int, ll>>> adj(n);
        vector<tuple<int, int, ll>> e;
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            ll w = rng() % 10;
            if (t % 2) w = 3 + rng() % 5;
            adj[u].push_back({v, w}), e.push_back({u, v, w});
        }
        int s = rng() % n, tt = rng() % n;
        // referência: relaxação repetida (Bellman-Ford simples)
        vll d(n, INF);
        d[s] = 0;
        for (int it = 0; it < n; it++)
            for (auto [u, v, w] : e) if (d[u] != INF) d[v] = min(d[v], d[u] + w);
        auto [dist, pai] = dijkstra(adj, s);
        assert(dist == d);
        for (int v = 0; v < n; v++) if (d[v] != INF) {
            vi c = refaz_caminho(pai, v);
            assert(c[0] == s && c.back() == v);
            ll tot = 0;
            for (int i = 0; i + 1 < sz(c); i++) {
                ll best = INF;
                for (auto [x, w] : adj[c[i]]) if (x == c[i + 1]) best = min(best, w);
                tot += best;
            }
            assert(tot == d[v]);
        }
        // cupom: referência em grafo de 2 camadas por relaxação
        vector<array<ll, 2>> dc(n, {INF, INF});
        dc[s][0] = 0;
        for (int it = 0; it < 2 * n; it++)
            for (auto [u, v, w] : e) for (int c = 0; c < 2; c++) if (dc[u][c] != INF) {
                dc[v][c] = min(dc[v][c], dc[u][c] + w);
                if (c == 0) dc[v][1] = min(dc[v][1], dc[u][0] + w / 2);
            }
        assert(com_cupom(adj, s, tt) == min(dc[tt][0], dc[tt][1]));
        // k menores: enumera passeios por DP de multiconjunto de comprimentos
        int k = 1 + rng() % 4;
        vll km = k_menores(adj, s, tt, k);
        // referência: todos os comprimentos de passeios com até 12 arestas
        // (pesos >= 0; com pesos 0 podem existir infinitos, então só
        // comparamos quando todos os pesos são positivos)
        bool pos = true;
        for (auto [u, v, w] : e) pos &= w > 0;
        if (pos && t % 2) {   // pesos >= 3: no máximo 4 arestas
            multiset<ll> all_len;
            function<void(int, ll, int)> go = [&](int u, ll len, int dep) {
                if (len > 14) return;
                if (u == tt) all_len.insert(len);
                for (auto [v, w] : adj[u]) go(v, len + w, dep + 1);
            };
            go(s, 0, 0);
            vll ref;
            for (ll x : all_len) { if (sz(ref) == k) break; ref.push_back(x); }
            // só vale se a k-ésima referência está bem abaixo do corte de 60
            // km[i] <= 14 deve coincidir com a referência
            vll km2;
            for (ll x : km) if (x <= 14) km2.push_back(x);
            vll ref2;
            for (ll x : ref) if (x <= 14) ref2.push_back(x);
            assert(km2 == ref2);
        }
    }
}
