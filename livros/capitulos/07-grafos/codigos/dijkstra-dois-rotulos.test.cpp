#include "dijkstra-dois-rotulos.cpp"
int main() {
    mt19937 rng(10);
    const ll INF = 1e15;
    auto floyd = [&](vector<vll> d) {
        int n = sz(d);
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        return d;
    };
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 7 + 1;
        vector<vll> w(n, vll(n, INF));
        vector<vector<pair<int, ll>>> adj(n);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
            if (rng() % 2) {
                w[i][j] = w[j][i] = rng() % 10;
                adj[i].push_back({j, w[i][j]}), adj[j].push_back({i, w[i][j]});
            }
        auto d = floyd(w);
        // várias origens, com cores (rótulos) que podem se repetir
        vector<tuple<ll, int, int>> ini;
        for (int q = rng() % 5; q--;) ini.push_back({rng() % 4, rng() % n, rng() % 3});
        auto r = dois_rotulos(adj, ini);
        for (int v = 0; v < n; v++) {
            map<int, ll> best;
            for (auto [d0, u, c] : ini)
                if (d[u][v] < INF) {
                    if (!best.count(c)) best[c] = INF;
                    best[c] = min(best[c], d0 + d[u][v]);
                }
            vll b;
            for (auto [c, x] : best) b.push_back(x);
            sort(all(b));
            for (int k = 0; k < 2; k++) {
                if (k < sz(b)) assert(r[v][k].d == b[k] && best[r[v][k].de] == b[k]);
                else assert(r[v][k].de == -1);
            }
            if (sz(b) >= 2) assert(r[v][0].de != r[v][1].de);
        }
        for (int s = 0; s < n; s++)
            for (auto [v, x] : desvios(adj, s)) {
                auto w2 = w;
                w2[s][v] = w2[v][s] = INF;
                ll y = floyd(w2)[s][v];
                assert(x == (y >= INF ? -1 : y));
            }
    }
}
