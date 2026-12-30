#include "binomial.cpp"
#include "pascal.cpp"
int main() {
    Comb c(2000);
    auto T = pascal(60, P);
    auto T7 = pascal(60, 6);                       // módulo não primo
    for (int n = 0; n <= 60; n++)
        for (int k = -1; k <= n + 1; k++) {
            ll e = (k < 0 || k > n) ? 0 : T[n][k];
            assert(c.C(n, k) == e);
            if (k >= 0 && k <= n) {
                assert(binom_exato(n, k) % P == T[n][k] && binom_exato(n, k) % 6 == T7[n][k]);
                ll a = 1;
                for (int i = 0; i < k; i++) a = a * (n - i) % P;
                assert(c.A(n, k) == a);
            }
        }
    assert(binom_exato(62, 31) == 465428353255261088LL && binom_exato(5, 7) == 0);
    assert(binom_exato(66, 33) == 7219428434016265740LL);
    assert(c.multinomial({2, 1, 1}) == 12);        // anagramas de AABN: 4!/2! = 12
    // estrelas e barras por força bruta
    for (int n = 0; n <= 8; n++)
        for (int k = 0; k <= 4; k++) {
            ll cnt = 0;
            function<void(int, int)> go = [&](int i, int resto) {
                if (i == k) { cnt += resto == 0; return; }
                for (int x = 0; x <= resto; x++) go(i + 1, resto - x);
            };
            go(0, n);
            assert(c.estrelas(n, k) == cnt);
        }
    // caminhos na grade com bloqueios, contra DP direta
    mt19937 rng(131);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 9, m = 1 + rng() % 9;
        set<pii> bl;
        int q = rng() % 6;
        for (int i = 0; i < q; i++) {
            pii p = {(int)(rng() % n), (int)(rng() % m)};
            if (p != pii{0, 0} && p != pii{n - 1, m - 1}) bl.insert(p);
        }
        vector<vll> d(n, vll(m, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                if (bl.count({i, j})) continue;
                if (i == 0 && j == 0) { d[i][j] = 1; continue; }
                d[i][j] = ((i ? d[i - 1][j] : 0) + (j ? d[i][j - 1] : 0)) % P;
            }
        assert(caminhos_grade(n, m, vector<pii>(all(bl)), c) == d[n - 1][m - 1]);
    }
}
