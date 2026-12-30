#include "bellman-ford.cpp"
int main() {
    mt19937 rng(101);
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 7, m = rng() % 14;
        vector<tuple<int, int, ll>> e;
        for (int i = 0; i < m; i++) e.push_back({(int)(rng() % n), (int)(rng() % n), (ll)(rng() % 12) - 3});
        int s = rng() % n;
        // referência: alcance + ciclos negativos via fecho
        vector<vector<bool>> r(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) r[i][i] = true;
        for (auto [u, v, w] : e) r[u][v] = true;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (r[i][k] && r[k][j]) r[i][j] = true;
        // vértices em ciclo negativo: relaxação de 2n rodadas a partir de todos
        vll pot(n, 0);
        for (int it = 0; it < n; it++) for (auto [u, v, w] : e) pot[v] = min(pot[v], pot[u] + w);
        vector<bool> neg(n, false);
        bool algum = false;
        for (auto [u, v, w] : e) if (pot[u] + w < pot[v]) neg[v] = true, algum = true;
        // fw[x][x] < 0 sse x está num passeio fechado negativo
        vector<vll> fw(n, vll(n, LLONG_MAX / 8));
        for (int i = 0; i < n; i++) fw[i][i] = 0;
        for (auto [u, v, w] : e) fw[u][v] = min(fw[u][v], w);
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (fw[i][k] < LLONG_MAX / 8 && fw[k][j] < LLONG_MAX / 8)
                fw[i][j] = min(fw[i][j], fw[i][k] + fw[k][j]);
        vll d = bellman_ford(n, e, s);
        vll ref(n, INF);
        ref[s] = 0;
        for (int it = 0; it < n - 1; it++) for (auto [u, v, w] : e) if (ref[u] != INF) ref[v] = min(ref[v], ref[u] + w);
        for (int v = 0; v < n; v++) {
            bool inf_neg = false;
            for (int x = 0; x < n; x++) if (fw[x][x] < 0 && r[s][x] && r[x][v]) inf_neg = true;
            if (!r[s][v]) assert(d[v] == INF);
            else if (inf_neg) assert(d[v] == -INF);
            else assert(d[v] == ref[v]);
        }
        vi c = ciclo_negativo(n, e);
        assert(c.empty() == !algum);
        if (!c.empty()) {
            ll tot = 0;
            for (int i = 0; i < sz(c); i++) {
                int u = c[i], v = c[(i + 1) % sz(c)];
                ll best = LLONG_MAX;
                for (auto [a, b, w] : e) if (a == u && b == v) best = min(best, w);
                assert(best != LLONG_MAX);
                tot += best;
            }
            assert(tot < 0);
        }
    }
}
