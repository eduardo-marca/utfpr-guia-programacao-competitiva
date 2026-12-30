#include "prufer.cpp"
// Definição: remove a menor folha n - 2 vezes, anotando o vizinho
vi ingenuo(vector<set<int>> g) {
    int n = sz(g);
    vi c;
    while (sz(c) < n - 2) {
        int f = 0;
        while (sz(g[f]) != 1) f++;
        int p = *g[f].begin();
        g[f].clear(), g[p].erase(f), c.push_back(p);
    }
    return c;
}
void confere(const vi& c, set<vector<pii>>* vistas = nullptr) {
    int n = sz(c) + 2;
    auto e = arvore_de(c);
    assert(sz(e) == n - 1);
    vector<vi> adj(n);
    vector<set<int>> g(n);
    vi comp(n);
    iota(all(comp), 0);
    for (auto& [a, b] : e) {
        if (n <= 60) {                             // sem ciclos: é árvore
            assert(comp[a] != comp[b]);
            int x = comp[a], y = comp[b];
            for (int& z : comp) if (z == x) z = y;
        }
        adj[a].push_back(b), adj[b].push_back(a);
        g[a].insert(b), g[b].insert(a);
        if (a > b) swap(a, b);
    }
    assert(prufer(adj) == c);
    if (n <= 60) assert(ingenuo(g) == c);
    vi vezes(n, 0);
    for (int v : c) vezes[v]++;
    for (int v = 0; v < n; v++) assert(vezes[v] == sz(adj[v]) - 1);
    if (vistas) sort(all(e)), vistas->insert(e);
}
int main() {
    // exemplo do texto
    vector<vi> adj(6);
    for (auto [a, b] : vector<pii>{{0, 3}, {1, 3}, {2, 3}, {3, 4}, {4, 5}})
        adj[a].push_back(b), adj[b].push_back(a);
    assert((prufer(adj) == vi{3, 3, 3, 4}));
    // todas as sequências: n^(n-2) árvores diferentes (Cayley)
    for (int n = 2; n <= 6; n++) {
        int total = 1;
        for (int i = 0; i < n - 2; i++) total *= n;
        set<vector<pii>> vistas;
        for (int m = 0; m < total; m++) {
            vi c(n - 2);
            for (int i = 0, x = m; i < n - 2; i++, x /= n) c[i] = x % n;
            confere(c, &vistas);
        }
        assert(sz(vistas) == total);
    }
    mt19937 rng(11);
    for (int t = 0; t < 500; t++) {
        vi c(rng() % 59);
        for (int& x : c) x = rng() % (sz(c) + 2);
        confere(c);
    }
    vi c(300000);                                  // grande: O(n)
    for (int& x : c) x = rng() % (sz(c) + 2);
    confere(c);
}
