#include "dp-arvore.cpp"
int main() {
    mt19937 rng(197);
    for (int t = 0; t < 400; t++) {
        int n = 1 + rng() % 12;
        vector<vi> adj(n);
        vector<pii> es;
        for (int v = 1; v < n; v++) {
            int p = rng() % v;
            adj[p].push_back(v), adj[v].push_back(p), es.push_back({p, v});
        }
        vll w(n);
        for (ll& x : w) x = rng() % 10;
        ll bi = 0;
        for (int S = 0; S < (1 << n); S++) {
            bool ok = true;
            for (auto [a, b] : es) if ((S >> a & 1) && (S >> b & 1)) ok = false;
            if (!ok) continue;
            ll s = 0;
            for (int v = 0; v < n; v++) if (S >> v & 1) s += w[v];
            bi = max(bi, s);
        }
        assert(independente_max(adj, w) == bi);
        int m = sz(es), bm = 0;
        for (int S = 0; S < (1 << m); S++) {
            vi usado(n, 0);
            bool ok = true;
            for (int i = 0; i < m; i++)
                if (S >> i & 1) {
                    if (usado[es[i].first]++ || usado[es[i].second]++) ok = false;
                }
            if (ok) bm = max(bm, __builtin_popcount(S));
        }
        assert(emparelhamento_arvore(adj) == bm);
    }
}
