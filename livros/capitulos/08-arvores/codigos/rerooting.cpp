// Rerooting: uma DP para todas as raízes em O(n). Árvore 0..n-1.
// Ordem BFS a partir de 0: subida (filhos antes do pai) calcula a DP de
// baixo; descida (pai antes dos filhos) leva a informação de cima.

// (1) Soma das distâncias de cada vértice a todos os outros
//     (CSES Tree Distances II). Trocar a raiz de p para o filho v
//     aproxima tam[v] vértices e afasta n - tam[v]:
//     res[v] = res[p] - tam[v] + (n - tam[v]).
vll soma_distancias(const vector<vi>& adj) {
    int n = sz(adj);
    vi ordem = {0}, pai(n, -1), tam(n, 1);
    for (int i = 0; i < sz(ordem); i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) pai[v] = ordem[i], ordem.push_back(v);
    vll baixo(n, 0), res(n);
    for (int i = n - 1; i > 0; i--) {           // subida
        int v = ordem[i];
        tam[pai[v]] += tam[v], baixo[pai[v]] += baixo[v] + tam[v];
    }
    res[0] = baixo[0];
    for (int i = 1; i < n; i++) {               // descida
        int v = ordem[i];
        res[v] = res[pai[v]] - tam[v] + (n - tam[v]);
    }
    return res;
}

// (2) Excentricidade: maior distância de cada vértice a outro
//     (CSES Tree Distances I). desce[v] = maior altura da subárvore;
//     sobe[v] = maior caminho que sai de v pelo pai. Para o filho v de p,
//     o melhor de p sem usar v vem do 1º ou do 2º maior filho de p.
vi excentricidade(const vector<vi>& adj) {
    int n = sz(adj);
    vi ordem = {0}, pai(n, -1);
    for (int i = 0; i < sz(ordem); i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) pai[v] = ordem[i], ordem.push_back(v);
    vi m1(n, 0), m2(n, 0), sobe(n, 0), res(n);  // dois maiores 1 + desce[filho]
    for (int i = n - 1; i > 0; i--) {
        int v = ordem[i], p = pai[v], c = m1[v] + 1;
        if (c > m1[p]) m2[p] = m1[p], m1[p] = c;
        else m2[p] = max(m2[p], c);
    }
    for (int i = 1; i < n; i++) {
        int v = ordem[i], p = pai[v];
        int sem_v = m1[p] == m1[v] + 1 ? m2[p] : m1[p];   // melhor de p sem v
        sobe[v] = 1 + max(sobe[p], sem_v);
    }
    for (int v = 0; v < n; v++) res[v] = max(m1[v], sobe[v]);
    return res;
}
