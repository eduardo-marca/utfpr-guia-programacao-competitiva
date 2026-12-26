// Small to large: número de cores distintas em cada subárvore
// (CSES Distinct Colors). Cada vértice herda o conjunto do filho com o
// maior conjunto (por swap, O(1)) e insere os menores nele. Cada cor
// muda de conjunto O(log n) vezes: O(n log^2 n) com set.
vi cores_distintas(const vector<vi>& adj, const vi& cor) {
    int n = sz(adj);
    vi ordem = {0}, pai(n, -1), res(n);
    for (int i = 0; i < sz(ordem); i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) pai[v] = ordem[i], ordem.push_back(v);
    vector<set<int>> s(n);
    for (int i = n - 1; i >= 0; i--) {          // filhos antes do pai
        int v = ordem[i];
        s[v].insert(cor[v]);
        res[v] = sz(s[v]);
        if (pai[v] == -1) continue;
        int p = pai[v];
        if (sz(s[p]) < sz(s[v])) swap(s[p], s[v]);   // menor no maior
        for (int c : s[v]) s[p].insert(c);
        s[v].clear();
    }
    return res;
}
