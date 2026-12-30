#include "mo-arvore.cpp"
mt19937 rng(813);
vector<vi> arvore_aleatoria(int n) {
    vector<vi> adj(n);
    for (int v = 1; v < n; v++) {
        int p = rng() % v;
        adj[p].push_back(v), adj[v].push_back(p);
    }
    return adj;
}
vi caminho(const vector<vi>& adj, int a, int b) {  // vértices de a até b
    int n = sz(adj);
    vi pai(n, -1), fila = {a};
    vector<bool> vis(n, false);
    vis[a] = true;
    for (int i = 0; i < sz(fila); i++)
        for (int v : adj[fila[i]])
            if (!vis[v]) vis[v] = true, pai[v] = fila[i], fila.push_back(v);
    vi c;
    for (int v = b; v != -1; v = pai[v]) c.push_back(v);
    return c;
}
int main() {
    for (int t = 0; t < 400; t++) {             // Mo em árvores
        int n = 1 + rng() % 40, q = 1 + rng() % 60;
        auto adj = arvore_aleatoria(n);
        vi val(n);
        for (int& x : val) x = rng() % max(1, n / 3);
        vector<pii> qs(q);
        for (auto& [a, b] : qs) a = rng() % n, b = rng() % n;
        vi res = mo_arvore(adj, val, qs);
        for (int i = 0; i < q; i++) {
            set<int> s;
            for (int v : caminho(adj, qs[i].first, qs[i].second)) s.insert(val[v]);
            assert(res[i] == sz(s));
        }
    }
    {                                           // tempo: n = q = 1e5
        int n = 100000;
        auto adj = arvore_aleatoria(n);
        vi val(n);
        for (int& x : val) x = rng() % n;
        vector<pii> qs(n);
        for (auto& [a, b] : qs) a = rng() % n, b = rng() % n;
        assert(sz(mo_arvore(adj, val, qs)) == n);
    }
    puts("ok");
}
