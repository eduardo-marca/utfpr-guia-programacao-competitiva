#include "sos.cpp"
#include "cht.cpp"
#include "li-chao.cpp"
#include "dc-opt.cpp"
#include "knuth.cpp"
#include "aliens.cpp"
int main() {
    mt19937 rng(6);
    // SOS contra O(3^n)
    for (int n = 0; n <= 8; n++) {
        vll f(1 << n);
        for (ll& x : f) x = (ll)(rng() % 21) - 10;
        vll a = f, b = f;
        sos_sub(a, n), sos_sup(b, n);
        for (int m = 0; m < (1 << n); m++) {
            ll e1 = 0, e2 = 0;
            for (int s = 0; s < (1 << n); s++) {
                if ((s & m) == s) e1 += f[s];
                if ((s & m) == m) e2 += f[s];
            }
            assert(a[m] == e1 && b[m] == e2);
        }
        inv_sub(a, n), inv_sup(b, n);
        assert(a == f && b == f);
    }
    // CHT e Li Chao contra força bruta
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 30;
        vector<pll> r(n);
        for (auto& [m, b] : r) m = (ll)(rng() % 21) - 10, b = (ll)(rng() % 201) - 100;
        sort(all(r), [](pll x, pll y) { return x.first > y.first; });
        CHT c;
        LiChao lc(-50, 50);
        for (int i = 0; i < n; i++) {
            c.add(r[i].first, r[i].second);
            auto [m2, b2] = r[rng() % (i + 1)];   // Li Chao em ordem qualquer
            lc.add(m2, b2), lc.add(r[i].first, r[i].second);
            for (int k = 0; k < 10; k++) {
                ll x = (ll)(rng() % 101) - 50, e = LLONG_MAX;
                for (int j = 0; j <= i; j++) e = min(e, r[j].first * x + r[j].second);
                assert(c.query(x) == e && lc.query(x) == e);
            }
        }
    }
    // D&C: partição em k blocos contra O(k n^2)
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 25, k = 1 + rng() % n;
        vll a(n);
        for (ll& x : a) x = rng() % 20;
        vector<vll> dp(k + 1, vll(n + 1, INF));
        dp[0][0] = 0;
        for (int c = 1; c <= k; c++)
            for (int i = 1; i <= n; i++) {
                ll s = 0;
                for (int j = i - 1; j >= 0; j--) {
                    s += a[j];
                    if (dp[c - 1][j] < INF) dp[c][i] = min(dp[c][i], dp[c - 1][j] + s * s);
                }
            }
        assert(particao_quadrados(a, k) == dp[k][n]);
    }
    // Knuth contra O(n^3)
    for (int t = 0; t < 200; t++) {
        int n = rng() % 25;
        vll a(n);
        for (ll& x : a) x = rng() % 30;
        vector<vll> dp(n, vll(n, 0));
        for (int len = 2; len <= n; len++)
            for (int i = 0, j = len - 1; j < n; i++, j++) {
                ll s = 0;
                for (int x = i; x <= j; x++) s += a[x];
                dp[i][j] = LLONG_MAX;
                for (int k = i; k < j; k++) dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j] + s);
            }
        assert(juntar_pilhas(a) == (n ? dp[0][n - 1] : 0));
    }
    // Aliens contra DP O(n k)
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 25;
        vll a(n);
        for (ll& x : a) x = (ll)(rng() % 41) - 20;
        int K = (n + 1) / 2;
        const ll NEG = LLONG_MIN / 4;
        // f[i][c]: melhor com c escolhidos entre a[0..i-1], último livre/usado
        vector<vector<array<ll, 2>>> f(n + 1, vector<array<ll, 2>>(K + 1, {NEG, NEG}));
        f[0][0][0] = 0;
        for (int i = 0; i < n; i++)
            for (int c = 0; c <= K; c++) {
                ll m = max(f[i][c][0], f[i][c][1]);
                if (m > NEG) f[i + 1][c][0] = max(f[i + 1][c][0], m);
                if (c < K && f[i][c][0] > NEG)
                    f[i + 1][c + 1][1] = max(f[i + 1][c + 1][1], f[i][c][0] + a[i]);
            }
        for (int k = 0; k <= K; k++)
            assert(k_nao_vizinhos(a, k) == max(f[n][k][0], f[n][k][1]));
    }
}
