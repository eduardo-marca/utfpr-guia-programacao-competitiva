#include "isolar-importantes.cpp"
mt19937 rng(813);
vector<vi> arvore_aleatoria(int n) {
    vector<vi> adj(n);
    for (int v = 1; v < n; v++) {
        int p = rng() % v;
        adj[p].push_back(v), adj[v].push_back(p);
    }
    return adj;
}
int isolar_bruto(const vector<vi>& adj, const vi& imp) {
    int n = sz(adj), melhor = INT_MAX;
    vector<bool> eh(n, false);
    for (int v : imp) eh[v] = true;
    for (int S = 0; S < (1 << n); S++) {
        bool ok = true;
        for (int v : imp) if (S >> v & 1) ok = false;
        if (!ok) continue;
        for (int a : imp) {                     // BFS de a sem os removidos
            vector<bool> vis(n, false);
            vi fila = {a};
            vis[a] = true;
            for (int i = 0; i < sz(fila); i++)
                for (int v : adj[fila[i]])
                    if (!(S >> v & 1) && !vis[v])
                        vis[v] = true, fila.push_back(v);
            for (int b : imp) if (b != a && vis[b]) ok = false;
        }
        if (ok) melhor = min(melhor, __builtin_popcount(S));
    }
    return melhor == INT_MAX ? -1 : melhor;
}
int main() {
    for (int t = 0; t < 1500; t++) {
        int n = 1 + rng() % 11;
        auto adj = arvore_aleatoria(n);
        int r = rng() % n;
        ArvoreVirtual av(adj, r);
        vi imp;
        for (int v = 0; v < n; v++) if (rng() % 3 == 0) imp.push_back(v);
        if (imp.empty()) imp.push_back(rng() % n);
        shuffle(all(imp), rng);
        auto [vs, pai] = av.constroi(imp);
        // conjunto esperado: importantes e LCAs de todos os pares
        set<int> esp;
        for (int a : imp) for (int b : imp) esp.insert(av.L.lca(a, b));
        assert(set<int>(all(vs)) == esp && sz(vs) == sz(esp));
        assert(sz(vs) <= 2 * sz(imp) - 1 && pai[0] == -1);
        for (int i = 1; i < sz(vs); i++) {      // pai = ancestral mais próximo
            int p = vs[pai[i]], u = av.L.up[0][vs[i]];
            while (!esp.count(u)) u = av.L.up[0][u];
            assert(p == u);
        }
        assert(isolar(av, imp) == isolar_bruto(adj, imp));
    }
    {                                           // tempo: n = 1e5, k = n/2
        int n = 100000;
        auto adj = arvore_aleatoria(n);
        ArvoreVirtual av(adj);
        vi imp(n / 2);
        iota(all(imp), n / 2);
        isolar(av, imp);
    }
    puts("ok");
}
