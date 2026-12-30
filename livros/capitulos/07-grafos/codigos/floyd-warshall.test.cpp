#include "floyd-warshall.cpp"
int main() {
    mt19937 rng(103);
    for (int t = 0; t < 400; t++) {
        int n = 1 + rng() % 7, m = rng() % 15;
        vector<vll> d0(n, vll(n, INF));
        for (int i = 0; i < n; i++) d0[i][i] = 0;
        vector<tuple<int, int, ll>> e;
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            ll w = rng() % 10;
            if (u != v) d0[u][v] = min(d0[u][v], w), e.push_back({u, v, w});
        }
        Floyd f(d0);
        for (int s = 0; s < n; s++) {
            vll ref(n, INF);
            ref[s] = 0;
            for (int it = 0; it < n; it++) for (auto [u, v, w] : e) if (ref[u] != INF) ref[v] = min(ref[v], ref[u] + w);
            for (int v = 0; v < n; v++) {
                assert(f.d[s][v] == ref[v]);
                vi c = f.caminho(s, v);
                if (ref[v] == INF) { assert(c.empty()); continue; }
                ll tot = 0;
                for (int i = 0; i + 1 < sz(c); i++) tot += d0[c[i]][c[i + 1]];
                assert(c[0] == s && c.back() == v && tot == ref[v]);
            }
        }
    }
    // ciclo negativo: 0 -> 1 -> 0 com soma -1
    vector<vll> d0 = {{0, 2, INF}, {-3, 0, 1}, {INF, INF, 0}};
    Floyd f(d0);
    assert(f.d[0][0] < 0 && f.d[1][1] < 0 && f.d[2][2] == 0);
}
