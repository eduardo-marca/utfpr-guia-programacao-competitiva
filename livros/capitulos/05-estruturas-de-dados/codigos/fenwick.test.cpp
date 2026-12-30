#include "fenwick.cpp"
#include "fenwick-intervalo.cpp"
#include "fenwick-2d.cpp"
int main() {
    mt19937 rng(59);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 30;
        Fenwick f(n);
        FenwickIntervalo fi(n);
        vll a(n, 0), b(n, 0);
        for (int it = 0; it < 100; it++) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            ll v = rng() % 10;
            f.add(l, v), a[l] += v;
            fi.add(l, r, v - 3);
            for (int i = l; i <= r; i++) b[i] += v - 3;
            assert(f.soma(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
            assert(fi.soma(l, r) == accumulate(b.begin() + l, b.begin() + r + 1, 0LL));
            ll k = rng() % 60;
            int e = 0;
            ll s = 0;
            while (e < n && s + a[e] < k) s += a[e++];
            assert(f.lower_bound(k) == e);
        }
    }
    for (int t = 0; t < 50; t++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 8;
        Fenwick2D f(n, m);
        vector<vll> g(n, vll(m, 0));
        for (int it = 0; it < 100; it++) {
            int x = rng() % n, y = rng() % m;
            ll v = (ll)(rng() % 9) - 4;
            f.add(x, y, v), g[x][y] += v;
            int x1 = rng() % n, x2 = rng() % n, y1 = rng() % m, y2 = rng() % m;
            if (x1 > x2) swap(x1, x2);
            if (y1 > y2) swap(y1, y2);
            ll s = 0;
            for (int i = x1; i <= x2; i++) for (int j = y1; j <= y2; j++) s += g[i][j];
            assert(f.soma(x1, y1, x2, y2) == s);
        }
    }
}
