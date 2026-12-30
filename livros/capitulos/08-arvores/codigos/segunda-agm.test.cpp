#include "segunda-agm.cpp"
int main() {
    mt19937 rng(239);
    for (int t = 0; t < 400; t++) {
        int n = 1 + rng() % 6, m = rng() % 10;
        vector<tuple<ll, int, int>> es;
        for (int i = 0; i < m; i++) es.push_back({(ll)(rng() % 10), (int)(rng() % n), (int)(rng() % n)});
        // força bruta: todos os subconjuntos de n-1 arestas que formam árvore
        vll custos;
        for (int S = 0; S < (1 << m); S++) {
            if (__builtin_popcount(S) != n - 1) continue;
            vi p(n); iota(all(p), 0);
            function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
            bool ok = true;
            ll c = 0;
            for (int i = 0; i < m; i++) if (S >> i & 1) {
                auto [w, u, v] = es[i];
                if (f(u) == f(v)) ok = false;
                p[f(u)] = f(v), c += w;
            }
            if (ok) custos.push_back(c);
        }
        sort(all(custos));
        ll esp = sz(custos) >= 2 ? custos[1] : -1;
        assert(segunda_agm(n, es) == esp);
        // maior aresta no caminho, contra DFS
        if (n >= 2) {
            vector<vector<pair<int, ll>>> adj(n);
            for (int v = 1; v < n; v++) {
                int p = rng() % v; ll w = rng() % 50;
                adj[p].push_back({v, w}), adj[v].push_back({p, w});
            }
            LCAPeso L(adj, rng() % n);
            for (int a = 0; a < n; a++) {
                vll mx(n, LLONG_MIN); vector<bool> vis(n, false);
                vi st = {a}; vis[a] = true;
                while (!st.empty()) {
                    int u = st.back(); st.pop_back();
                    for (auto [v, w] : adj[u]) if (!vis[v]) vis[v] = true, mx[v] = max(mx[u], w), st.push_back(v);
                }
                for (int b = 0; b < n; b++) assert(L.maior(a, b) == mx[b]);
            }
        }
    }
}
