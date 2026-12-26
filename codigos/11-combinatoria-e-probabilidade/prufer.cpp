// Código de Prüfer: bijeção entre as árvores rotuladas com vértices
// 0..n-1 (n >= 2) e as sequências de n - 2 valores em [0, n). O(n).
//   prufer(adj): sequência da árvore dada por listas de adjacência
//   arvore_de(c): arestas da árvore cuja sequência é c (n = sz(c) + 2)
// Cada vértice v aparece grau(v) - 1 vezes na sequência.
// Árvore aleatória uniforme: arvore_de com n - 2 valores sorteados.
vi prufer(const vector<vi>& adj) {
    int n = sz(adj);
    vi pai(n, -1), grau(n), ordem = {n - 1}, c;
    for (int i = 0; i < sz(ordem); i++) {     // enraíza em n - 1, que
        int u = ordem[i];                     // nunca é removido
        grau[u] = sz(adj[u]);
        for (int v : adj[u])
            if (v != pai[u]) pai[v] = u, ordem.push_back(v);
    }
    for (int i = 0; i < n && sz(c) < n - 2; i++) {
        // remove a folha i; o pai, se virar folha menor que i, é o próximo
        for (int v = i; v <= i && grau[v] == 1 && sz(c) < n - 2;) {
            grau[v] = 0;
            v = pai[v];
            grau[v]--;
            c.push_back(v);
        }
    }
    return c;
}

vector<pii> arvore_de(const vi& c) {
    int n = sz(c) + 2, k = 0;
    vi grau(n, 1);
    for (int v : c) grau[v]++;
    vector<pii> arestas;
    for (int i = 0; i < n && k < n - 2; i++)
        for (int v = i; v <= i && grau[v] == 1 && k < n - 2;) {
            grau[v] = 0;                      // v é a menor folha
            arestas.push_back({v, c[k]});
            v = c[k++];
            grau[v]--;
        }
    int u = 0;                                // sobram n - 1 e mais um
    while (u < n - 1 && grau[u] != 1) u++;
    arestas.push_back({u, n - 1});
    return arestas;
}
