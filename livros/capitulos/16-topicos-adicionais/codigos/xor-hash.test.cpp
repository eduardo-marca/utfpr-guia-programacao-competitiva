#include "xor-hash.cpp"
bool conexo(int n, const vector<pii>& es, int x, int y) {   // sem x e y
    vi p(n); iota(all(p), 0);
    function<int(int)> f = [&](int a) { return p[a] == a ? a : p[a] = f(p[a]); };
    for (int i = 0; i < sz(es); i++)
        if (i != x && i != y) p[f(es[i].first)] = f(es[i].second);
    for (int v = 0; v < n; v++) if (f(v) != f(0)) return false;
    return true;
}
int main() {
    mt19937 g(1616);
    for (int t = 0; t < 500; t++) {
        int n = 1 + g() % 25;
        vll a(n);
        for (ll& v : a) v = g() % 4;
        ll esp = 0;
        for (int l = 0; l < n; l++) {
            map<ll, int> c;
            for (int r = l; r < n; r++) {
                c[a[r]]++;
                bool ok = true;
                for (auto [v, k] : c) if (k % 2) ok = false;
                esp += ok;
            }
        }
        assert(subvetores_pares(a) == esp);
    }
    for (int t = 0; t < 3000; t++) {
        int n = 1 + g() % 8, m = g() % 12;
        vector<pii> es;
        for (int v = 1; v < n; v++) es.push_back({(int)(g() % v), v});  // conexo
        for (int i = 0; i < m; i++) es.push_back({(int)(g() % n), (int)(g() % n)});
        shuffle(all(es), g);
        auto rot = rotulos_corte(n, es);
        int M = sz(es);
        for (int e = 0; e < M; e++) {
            assert((rot[e] == 0) == !conexo(n, es, e, -1));
            for (int f = e + 1; f < M; f++) {
                bool desc = !conexo(n, es, e, f);
                bool pred = rot[e] == 0 || rot[f] == 0 || rot[e] == rot[f];
                assert(desc == pred);
            }
        }
    }
    puts("ok");
}
