// Compara com a função guardada ponto a ponto num intervalo.
#include "slope-trick.cpp"

int main() {
    mt19937 rng(6);
    for (int t = 0; t < 500; t++) {
        const int M = 200;                // x em [-M, M]; confere o miolo
        vll f(2 * M + 1, 0);
        SlopeTrick s;
        for (int k = 0; k < 12; k++) {
            int op = rng() % 6;
            ll a = (int)(rng() % 21) - 10, b = a + rng() % 5;
            vll g = f;
            if (op == 0) s.rampa_dir(a);
            if (op == 1) s.rampa_esq(a);
            if (op == 2) s.modulo(a);
            if (op == 3) s.min_prefixo();
            if (op == 4) s.min_sufixo();
            if (op == 5) a /= 5, b = a + rng() % 3, s.desliza(a, b);
            for (int i = 0; i <= 2 * M; i++) {
                ll x = i - M;
                if (op == 0) g[i] += max(0LL, x - a);
                if (op == 1) g[i] += max(0LL, a - x);
                if (op == 2) g[i] += abs(x - a);
                if (op == 3 && i) g[i] = min(g[i], g[i - 1]);
                if (op == 5) {
                    g[i] = LLONG_MAX;
                    for (ll d = a; d <= b; d++)
                        g[i] = min(g[i], f[clamp(i - d, 0LL, 2LL * M)]);
                }
            }
            if (op == 4)
                for (int i = 2 * M - 1; i >= 0; i--) g[i] = min(g[i], g[i + 1]);
            f = g;
            auto L = s.L;
            auto R = s.R;
            vll l, r;
            for (; !L.empty(); L.pop()) l.push_back(L.top() + s.somaL);
            for (; !R.empty(); R.pop()) r.push_back(R.top() + s.somaR);
            for (ll x = -60; x <= 60; x++) {
                ll v = s.minimo;
                for (ll p : l) v += max(0LL, p - x);
                for (ll p : r) v += max(0LL, x - p);
                assert(v == f[x + M]);
            }
        }
    }
    for (int t = 0; t < 1000; t++) {      // b não decrescente, por DP
        int n = rng() % 7 + 1;
        vll a(n), d(10, 0);
        for (ll& x : a) x = rng() % 10;
        for (ll x : a) {
            for (int v = 0; v < 10; v++) {
                if (v) d[v] = min(d[v], d[v - 1]);
            }
            for (int v = 0; v < 10; v++) d[v] += abs(v - x);
        }
        auto [c, b] = nao_decrescente(a);
        assert(c == *min_element(all(d)) && is_sorted(all(b)));
        ll s = 0;
        for (int i = 0; i < n; i++) s += abs(a[i] - b[i]);
        assert(s == c);
    }
    // figura e exemplo do texto
    SlopeTrick f;
    f.modulo(2), f.modulo(5);
    assert(f.minimo == 3 && f.esq() == 2 && f.dir() == 5);
    assert(sz(f.L) == 2 && sz(f.R) == 2);
    SlopeTrick g;
    vll a4 = {3, 1, 4, 2}, m4 = {0, 2, 2, 4}, l4 = {3, 1, 4, 2};
    for (int i = 0; i < 4; i++) {
        g.modulo(a4[i]), g.min_prefixo();
        assert(g.minimo == m4[i] && g.esq() == l4[i] && sz(g.L) == i + 1);
    }
    assert(nao_decrescente({3, 1, 4, 2}) == make_pair(4LL, vll({1, 1, 2, 2})));
    // com crescente estrito, use a[i] - i (Codeforces 713C)
    vll a = {2, 1, 5, 11, 5, 9, 11}, e = {5, 4, 3, 2, 1};
    for (int i = 0; i < 7; i++) a[i] -= i;
    for (int i = 0; i < 5; i++) e[i] -= i;
    assert(nao_decrescente(a).first == 9 && nao_decrescente(e).first == 12);
}
