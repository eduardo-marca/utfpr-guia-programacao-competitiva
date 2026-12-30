#include "block-cut.cpp"
// força bruta: a alcança b sem passar por c (c = -1: sem restrição)?
bool alcanca(int n, const vector<pii>& es, int a, int b, int c, int sem_e) {
    if (a == c || b == c) return false;
    vector<vi> adj(n);
    for (int i = 0; i < sz(es); i++) if (i != sem_e) {
        auto [u, v] = es[i];
        adj[u].push_back(v), adj[v].push_back(u);
    }
    vector<bool> vis(n, false);
    vi fila = {a};
    vis[a] = true;
    for (int i = 0; i < sz(fila); i++)
        for (int v : adj[fila[i]])
            if (v != c && !vis[v]) vis[v] = true, fila.push_back(v);
    return vis[b];
}
int main() {
    mt19937 rng(4242);
    for (int t = 0; t < 3000; t++) {
        int n = 1 + rng() % 9, m = rng() % 13;
        Pontes g(n);
        vector<pii> es;
        for (int i = 0; i < m && n > 1; i++) {
            int u = rng() % n, v = rng() % n;
            if (u == v) continue;
            g.add(u, v), es.push_back({u, v});
        }
        g.resolve();
        BlockCut bc(g);
        for (int a = 0; a < n; a++)
            for (int b = 0; b < n; b++)
                for (int c = 0; c < n; c++)
                    assert(bc.evita(a, b, c) == alcanca(n, es, a, b, c, -1));
        // 2-aresta-conexas: mesma componente <=> conectados sem cada aresta
        vi comp = comp_2ac(g);
        for (int a = 0; a < n; a++)
            for (int b = 0; b < n; b++) {
                bool ok = alcanca(n, es, a, b, -1, -1);
                for (int e = 0; e < sz(es); e++)
                    ok = ok && alcanca(n, es, a, b, -1, e);
                assert((comp[a] == comp[b]) == ok);
            }
    }
    // grafo maior: caminho com um ciclo (DFS de Pontes é recursiva)
    int n = 20000;
    Pontes g(n);
    for (int i = 0; i + 1 < n; i++) g.add(i, i + 1);
    g.add(0, n / 2);
    g.resolve();
    BlockCut bc(g);
    assert(bc.evita(1, n / 2 - 1, n / 4) && !bc.evita(1, n - 1, n / 2));
    assert(!bc.evita(n / 2 + 1, n - 1, n / 2 + 5));
    puts("ok");
}
