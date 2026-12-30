#include "segtree-lazy.cpp"
#include "segtree-descida.cpp"
#include "sqrt.cpp"
int main() {
    mt19937 rng(173);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 30;
        vll a(n);
        for (ll& v : a) v = (ll)(rng() % 21) - 10;
        SegLazy s(a);
        SqrtDecomp q(a);
        for (int k = 0; k < 300; k++) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            ll v = (ll)(rng() % 21) - 10;
            int op = rng() % 4;
            if (op == 0) { s.somar(l, r, v); q.somar(l, r, v); for (int i = l; i <= r; i++) a[i] += v; }
            else if (op == 1) {
                s.atribuir(l, r, v);
                for (int i = l; i <= r; i++) q.somar(i, i, v - a[i]), a[i] = v;
            } else {
                ll s1 = 0, mn = LLONG_MAX;
                for (int i = l; i <= r; i++) s1 += a[i], mn = min(mn, a[i]);
                assert(s.soma(l, r) == s1 && s.minimo(l, r) == mn && q.soma(l, r) == s1);
            }
        }
    }
    // descida: teste independente
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 40;
        vll a(n);
        for (ll& v : a) v = rng() % 20;
        SegMax m(a);
        for (int k = 0; k < 300; k++) {
            if (rng() % 2) { int i = rng() % n; ll v = rng() % 20; m.update(i, v); a[i] = v; }
            int l = rng() % n; ll x = rng() % 22;
            int e = -1;
            for (int i = l; i < n; i++) if (a[i] >= x) { e = i; break; }
            assert(m.primeiro(l, x) == e);
        }
    }
}
