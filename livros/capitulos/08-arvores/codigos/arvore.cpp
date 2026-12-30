// Árvore com n vértices (0..n-1) e listas de adjacência adj.
// Enraíza em r com uma BFS (sem recursão): pai, profundidade, ordem BFS
// (todo pai antes dos filhos) e tamanho das subárvores. O(n).
struct Arvore {
    int n;
    vi pai, prof, tam, ordem;
    Arvore(const vector<vi>& adj, int r = 0)
        : n(sz(adj)), pai(n, -1), prof(n, 0), tam(n, 1), ordem{r} {
        for (int i = 0; i < sz(ordem); i++) {
            int u = ordem[i];
            for (int v : adj[u])
                if (v != pai[u])
                    pai[v] = u, prof[v] = prof[u] + 1, ordem.push_back(v);
        }
        for (int i = n - 1; i > 0; i--) tam[pai[ordem[i]]] += tam[ordem[i]];
    }
};

// Distâncias (em arestas) de s a todos os vértices. O(n).
vi distancias(const vector<vi>& adj, int s) {
    vi d(sz(adj), -1), fila = {s};
    d[s] = 0;
    for (int i = 0; i < sz(fila); i++)
        for (int v : adj[fila[i]])
            if (d[v] == -1) d[v] = d[fila[i]] + 1, fila.push_back(v);
    return d;
}

// Diâmetro: maior caminho da árvore, com duas BFS. Devolve o caminho
// (vértices de uma ponta à outra); o comprimento é sz(caminho) - 1. O(n).
vi diametro(const vector<vi>& adj) {
    vi d0 = distancias(adj, 0);
    int a = max_element(all(d0)) - d0.begin();  // vértice mais longe de 0
    vi da = distancias(adj, a);
    int b = max_element(all(da)) - da.begin();  // mais longe de a
    vi caminho = {b};
    while (caminho.back() != a) {               // volta de b até a
        int u = caminho.back();
        for (int v : adj[u])
            if (da[v] == da[u] - 1) { caminho.push_back(v); break; }
    }
    return caminho;
}

// Centro(s): vértice(s) do meio do diâmetro, que minimizam a maior
// distância a qualquer outro vértice. Um ou dois vértices. O(n).
vi centros(const vector<vi>& adj) {
    vi c = diametro(adj);
    int L = sz(c) - 1;
    if (L % 2 == 0) return {c[L / 2]};
    return {c[L / 2], c[L / 2 + 1]};
}
