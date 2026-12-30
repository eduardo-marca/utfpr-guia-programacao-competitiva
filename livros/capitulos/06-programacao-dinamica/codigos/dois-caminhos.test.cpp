#include "dois-caminhos.cpp"
int main() {
    // texto: o melhor caminho sozinho (4) mais o melhor segundo daria 5
    assert(dois_caminhos({{0, 0, 1}, {1, 1, 2}, {0, 1, 0}}) == 6);
    mt19937 rng(6);
    int pior = 0;
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 4 + 1;
        vector<vll> g(n, vll(n));
        for (auto& l : g) for (ll& x : l) x = (int)(rng() % 14) - 4;
        vector<vector<pii>> cam;
        for (int m = 0; m < 1 << (2 * n - 2); m++)
            if (__builtin_popcount(m) == n - 1) {
                vector<pii> c = {{0, 0}};
                for (int b = 0; b < 2 * n - 2; b++) {
                    auto [i, j] = c.back();
                    c.push_back(m >> b & 1 ? pii(i + 1, j) : pii(i, j + 1));
                }
                cam.push_back(c);
            }
        ll best = LLONG_MIN, um = LLONG_MIN, gul = LLONG_MIN;
        for (auto& a : cam) {
            ll sa = 0;
            for (auto [i, j] : a) sa += g[i][j];
            ll mb = LLONG_MIN;
            for (auto& b : cam) {
                ll s = sa;
                for (int k = 0; k < sz(b); k++)
                    if (a[k] != b[k]) s += g[b[k].first][b[k].second];
                mb = max(mb, s);
            }
            best = max(best, mb);
            if (sa > um) um = sa, gul = mb;
            else if (sa == um) gul = max(gul, mb);
        }
        assert(dois_caminhos(g) == best);
        pior += gul < best;
    }
    assert(pior > 0);      // o guloso "melhor caminho, depois o segundo" falha
}
