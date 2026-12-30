#include "dsu.cpp"
#include "dsu-paridade.cpp"
int main() {
    mt19937 rng(47);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 30;
        DSU d(n);
        vi comp(n);
        iota(all(comp), 0);                      // força bruta: rótulos
        for (int it = 0; it < 60; it++) {
            int a = rng() % n, b = rng() % n;
            bool novo = comp[a] != comp[b];
            assert(d.unir(a, b) == novo);
            int ca = comp[a], cb = comp[b];
            for (int& c : comp) if (c == cb) c = ca;
            int x = rng() % n, y = rng() % n;
            assert(d.mesmo(x, y) == (comp[x] == comp[y]));
            assert(d.tamanho(x) == count(all(comp), comp[x]));
            assert(d.componentes == sz(set<int>(all(comp))));
        }
    }
    for (int t = 0; t < 300; t++) {              // paridade: grafo bipartido?
        int n = 2 + rng() % 8, m = rng() % 12;
        vector<array<int, 3>> e(m);
        for (auto& [a, b, w] : e) a = rng() % n, b = rng() % n, w = rng() % 2;
        DSUParidade dp(n);
        bool ok = true;
        for (auto [a, b, w] : e) ok &= dp.unir(a, b, w);
        bool bruta = false;                      // existe coloração válida?
        for (int m2 = 0; m2 < (1 << n) && !bruta; m2++) {
            bool v = true;
            for (auto [a, b, w] : e) v &= ((m2 >> a & 1) ^ (m2 >> b & 1)) == w;
            bruta = v;
        }
        assert(ok == bruta);
    }
}
