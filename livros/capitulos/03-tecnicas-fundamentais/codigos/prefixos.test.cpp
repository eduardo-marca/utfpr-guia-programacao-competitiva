#include "prefixos.cpp"
int main() {
    mt19937 rng(11);
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 15, m = 1 + rng() % 15;
        vll a(n);
        for (ll& x : a) x = (ll)(rng() % 21) - 10;
        Prefixo1D p(a);
        for (int l = 0; l < n; l++)
            for (int r = l; r < n; r++)
                assert(p.soma(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
        ll x = (ll)(rng() % 11) - 5, cnt = 0;
        for (int l = 0; l < n; l++)
            for (int r = l; r < n; r++)
                cnt += accumulate(a.begin() + l, a.begin() + r + 1, 0LL) == x;
        assert(contar_soma_x(a, x) == cnt);

        vector<vll> g(n, vll(m));
        for (auto& row : g) for (ll& v : row) v = (ll)(rng() % 9) - 4;
        Prefixo2D q(g);
        for (int k = 0; k < 50; k++) {
            int x1 = rng() % n, x2 = rng() % n, y1 = rng() % m, y2 = rng() % m;
            if (x1 > x2) swap(x1, x2);
            if (y1 > y2) swap(y1, y2);
            ll s = 0;
            for (int i = x1; i <= x2; i++) for (int j = y1; j <= y2; j++) s += g[i][j];
            assert(q.soma(x1, y1, x2, y2) == s);
        }

        Diferencas d(n);
        vll ref(n, 0);
        for (int k = 0; k < 20; k++) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            ll v = (ll)(rng() % 7) - 3;
            d.somar(l, r, v);
            for (int i = l; i <= r; i++) ref[i] += v;
        }
        assert(d.construir() == ref);
    }
}
