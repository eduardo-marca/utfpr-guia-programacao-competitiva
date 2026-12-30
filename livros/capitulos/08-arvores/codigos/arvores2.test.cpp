#include "hld.cpp"
#include "centroide.cpp"
#include "caminhos-k.cpp"
vector<vi> arvore(int n, mt19937& rng) {
    vector<vi> adj(n);
    vi rot(n);
    iota(all(rot), 0), shuffle(all(rot), rng);
    for (int i = 1; i < n; i++) {
        int p = rng() % 3 ? i - 1 : rng() % i;     // às vezes caminhos longos
        adj[rot[i]].push_back(rot[p]), adj[rot[p]].push_back(rot[i]);
    }
    return adj;
}
vi caminho_bruto(const vector<vi>& adj, int u, int v) {
    int n = sz(adj);
    vi pai(n, -1), fila = {u};
    vector<bool> vis(n, false);
    vis[u] = true;
    for (int i = 0; i < sz(fila); i++)
        for (int w : adj[fila[i]]) if (!vis[w]) vis[w] = true, pai[w] = fila[i], fila.push_back(w);
    vi r;
    for (int x = v; x != -1; x = pai[x]) r.push_back(x);
    return r;    // de v até u
}
int main() {
    mt19937 rng(8);
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 40, raiz = rng() % n;
        auto adj = arvore(n, rng);
        HLD h(adj, raiz);
        vll val(n), seg(n);                          // seg: valores por pos
        for (int v = 0; v < n; v++) val[v] = rng() % 100, seg[h.pos[v]] = val[v];
        for (int k = 0; k < 100; k++) {
            int u = rng() % n, v = rng() % n;
            if (rng() % 3 == 0) { ll x = rng() % 100; val[u] = x, seg[h.pos[u]] = x; continue; }
            vi c = caminho_bruto(adj, u, v);
            ll e = 0, s = 0, ea = 0, sa = 0;
            for (int x : c) e += val[x];
            h.caminho(u, v, [&](int l, int r) { for (int i = l; i <= r; i++) s += seg[i]; });
            // arestas: peso de (pai[x], x) guardado em x
            int l = h.lca(u, v);
            for (int x : c) if (x != l) ea += val[x];
            h.caminho(u, v, [&](int a, int b) { for (int i = a; i <= b; i++) sa += seg[i]; }, true);
            assert(e == s && ea == sa);
            // LCA: vértice do caminho mais raso
            int best = c[0];
            for (int x : c) if (h.prof[x] < h.prof[best]) best = x;
            assert(l == best);
            // subárvore contígua
            ll st = 0, sb = 0;
            for (int i = h.pos[u]; i < h.pos[u] + h.tam[u]; i++) st += seg[i];
            for (int x = 0; x < n; x++) {
                bool dentro = false;
                for (int y = x; y != -1; y = h.pai[y]) if (y == u) dentro = true;
                if (dentro) sb += val[x];
            }
            assert(st == sb);
        }
    }
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 40;
        auto adj = arvore(n, rng);
        Centroide c(adj);
        int maxniv = 0;
        for (int v = 0; v < n; v++) maxniv = max(maxniv, c.nivel[v]);
        assert((1 << maxniv) <= n);
        vector<vi> d(n);
        for (int v = 0; v < n; v++) {
            d[v].assign(n, 0);
            for (int w = 0; w < n; w++) d[v][w] = sz(caminho_bruto(adj, v, w)) - 1;
        }
        vector<bool> marc(n, false);
        for (int k = 0; k < 60; k++) {
            int v = rng() % n;
            if (rng() % 2) { c.marca(v), marc[v] = true; continue; }
            ll e = LLONG_MAX / 2;
            for (int w = 0; w < n; w++) if (marc[w]) e = min(e, (ll)d[v][w]);
            assert(c.mais_proximo(v) == e);
        }
        for (int k = 0; k <= n; k++) {
            ll e = 0;
            for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) e += d[a][b] == k;
            assert(caminhos_k(adj, k) == e);
        }
    }
}
