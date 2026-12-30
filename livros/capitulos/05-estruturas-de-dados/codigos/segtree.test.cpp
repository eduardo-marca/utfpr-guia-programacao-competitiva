#include "segtree.cpp"
#include "segtree-iterativa.cpp"
int main() {
    mt19937 rng(61);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 40;
        vll a(n);
        for (ll& v : a) v = (ll)(rng() % 100) - 50;
        SegTree s(a);
        SegIt<ll> mn(n, LLONG_MAX, [](ll x, ll y) { return min(x, y); });
        // operação NÃO comutativa: concatenação de strings
        SegIt<string> cat(n, "", [](string x, string y) { return x + y; });
        for (int i = 0; i < n; i++) mn.t[n + i] = a[i], cat.t[n + i] = string(1, 'a' + i % 26);
        mn.build(), cat.build();
        string ref(n, ' ');
        for (int i = 0; i < n; i++) ref[i] = 'a' + i % 26;
        for (int it = 0; it < 100; it++) {
            int i = rng() % n;
            ll v = (ll)(rng() % 100) - 50;
            char c = 'A' + rng() % 26;
            a[i] = v, s.update(i, v), mn.update(i, v);
            ref[i] = c, cat.update(i, string(1, c));
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            assert(s.query(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
            assert(mn.query(l, r + 1) == *min_element(a.begin() + l, a.begin() + r + 1));
            assert(cat.query(l, r + 1) == ref.substr(l, r - l + 1));
        }
    }
}
