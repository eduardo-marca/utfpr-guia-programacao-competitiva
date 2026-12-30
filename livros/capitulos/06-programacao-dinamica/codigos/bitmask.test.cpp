#include "tsp.cpp"
#include "perfil.cpp"
ll bruto_ladrilhos(int n, int m) {              // backtracking célula a célula
    vector<vector<bool>> oc(n, vector<bool>(m));
    function<ll(int)> go = [&](int k) -> ll {
        if (k == n * m) return 1;
        int i = k / m, j = k % m;
        if (oc[i][j]) return go(k + 1);
        ll r = 0;
        if (j + 1 < m && !oc[i][j + 1]) { oc[i][j] = oc[i][j + 1] = true; r += go(k + 1); oc[i][j] = oc[i][j + 1] = false; }
        if (i + 1 < n) { oc[i][j] = oc[i + 1][j] = true; r += go(k + 1); oc[i][j] = oc[i + 1][j] = false; }
        return r;
    };
    return go(0);
}
int main() {
    assert(ladrilhos(4, 7, 1000000007) == 781);     // exemplo do CSES
    for (int n = 1; n <= 4; n++)
        for (int m = 1; m <= 6; m++) assert(ladrilhos(n, m, 1e18) == bruto_ladrilhos(n, m));
    mt19937 rng(193);
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 7;
        vector<vll> w(n, vll(n));
        for (auto& r : w) for (ll& x : r) x = rng() % 100;
        // força bruta: permutações começando em 0
        vi p(n); iota(all(p), 0);
        ll best = LLONG_MAX, bd = LLONG_MAX;
        do {
            if (p[0] == 0) {
                ll c = 0;
                for (int i = 0; i < n; i++) c += n == 1 ? 0 : w[p[i]][p[(i + 1) % n]];
                best = min(best, c);
            }
            ll d = 0;
            for (int i = 0; i < n; i++) d += w[i][p[i]];
            bd = min(bd, d);
        } while (next_permutation(all(p)));
        auto [c, ciclo] = tsp(w);
        assert(c == best && sz(ciclo) == n && ciclo[0] == 0);
        vi ord = ciclo; sort(all(ord));
        for (int i = 0; i < n; i++) assert(ord[i] == i);
        ll cc = 0;
        for (int i = 0; i < n && n > 1; i++) cc += w[ciclo[i]][ciclo[(i + 1) % n]];
        assert(cc == c);
        assert(designacao(w) == bd);
    }
}
