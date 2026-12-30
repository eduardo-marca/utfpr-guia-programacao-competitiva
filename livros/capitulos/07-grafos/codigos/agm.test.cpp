#include "kruskal.cpp"
#include "prim.cpp"
int main() {
    mt19937 rng(107);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 6, m = rng() % 10;
        vector<tuple<ll, int, int>> e;
        for (int i = 0; i < m; i++) e.push_back({(ll)(rng() % 10), (int)(rng() % n), (int)(rng() % n)});
        // força bruta: melhor subconjunto de arestas que forma floresta geradora maximal
        auto comps = [&](int mk) {
            vi p(n); iota(all(p), 0);
            function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
            int c = n; bool aciclico = true;
            for (int i = 0; i < m; i++) if (mk >> i & 1) {
                auto [w, u, v] = e[i];
                int a = f(u), b = f(v);
                if (a == b) aciclico = false; else p[a] = b, c--;
            }
            return pair<int, bool>{c, aciclico};
        };
        int minc = comps((1 << m) - 1).first;
        ll best = LLONG_MAX;
        for (int mk = 0; mk < (1 << m); mk++) {
            auto [c, ac] = comps(mk);
            if (c != minc || !ac) continue;
            ll s = 0;
            for (int i = 0; i < m; i++) if (mk >> i & 1) s += get<0>(e[i]);
            best = min(best, s);
        }
        auto [custo, usadas] = kruskal(n, e);
        assert(custo == best && sz(usadas) == n - minc);
        if (minc == 1) {
            vector<vector<pair<int, ll>>> adj(n);
            for (auto [w, u, v] : e) adj[u].push_back({v, w}), adj[v].push_back({u, w});
            assert(prim(adj) == best);
        }
    }
}
