#include "conectividade-offline.cpp"
int comps(int n, const set<pii>& es) {
    vi p(n); iota(all(p), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    int c = n;
    for (auto [u, v] : es) if (f(u) != f(v)) p[f(u)] = f(v), c--;
    return c;
}
int main() {
    mt19937 rng(179);
    // rollback com comparação contra recomputação
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 10;
        DSURollback d(n);
        vector<pii> ops;
        vector<int> marcas;
        for (int k = 0; k < 40; k++) {
            if (rng() % 4 == 0) marcas.push_back(sz(ops)), ops.push_back({-1, -1});
            int u = rng() % n, v = rng() % n;
            d.unir(u, v);
            ops.push_back({u, v});
            if (rng() % 5 == 0 && !marcas.empty()) {
                // volta até a última marca
                int pos = marcas.back(); marcas.pop_back();
                // recalcula o momento: número de uniões efetivas antes de pos
                DSURollback e(n);
                for (int i = 0; i < pos; i++) if (ops[i].first >= 0) e.unir(ops[i].first, ops[i].second);
                d.desfaz(e.momento());
                ops.resize(pos);
                set<pii> es;
                for (auto [a, b] : ops) if (a >= 0) es.insert({a, b});
                assert(d.componentes == comps(n, es));
                for (int x = 0; x < n; x++) for (int y = 0; y < n; y++)
                    assert((d.find(x) == d.find(y)) == (e.find(x) == e.find(y)));
            }
        }
    }
    // conectividade offline contra força bruta
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 8, q = rng() % 40;
        set<pii> es;
        vector<array<int, 3>> ev;
        vi esperado;
        for (int i = 0; i < q; i++) {
            if (!es.empty() && rng() % 2) {
                auto it = es.begin(); advance(it, rng() % sz(es));
                ev.push_back({0, it->second, it->first});   // remove (ordem trocada)
                es.erase(it);
            } else {
                int u = rng() % n, v = rng() % n;
                pii e = {min(u, v), max(u, v)};
                if (es.count(e)) { i--; if (n == 1 && sz(es) == 1) break; continue; }
                ev.push_back({1, u, v});
                es.insert(e);
            }
            esperado.push_back(comps(n, es));
        }
        assert(conectividade(n, ev) == esperado);
    }
}
