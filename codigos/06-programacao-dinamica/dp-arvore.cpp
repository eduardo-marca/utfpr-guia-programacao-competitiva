// DP em árvores (árvore com n vértices, adj = listas de adjacência,
// raiz 0). Processa os vértices em ordem inversa de uma BFS, de modo que
// os filhos vêm antes do pai (sem recursão). O(n).

// (1) Conjunto independente de peso máximo: nenhum par de vértices
//     escolhidos é vizinho. dp0[v]/dp1[v] = melhor na subárvore de v
//     sem/com v escolhido.
ll independente_max(const vector<vi>& adj, const vll& w) {
    int n = sz(adj);
    vi ordem = {0}, pai(n, -1);
    for (int i = 0; i < sz(ordem); i++)
        for (int u : adj[ordem[i]])
            if (u != pai[ordem[i]]) pai[u] = ordem[i], ordem.push_back(u);
    vll dp0(n, 0), dp1(n, 0);
    for (int i = n - 1; i >= 0; i--) {
        int v = ordem[i];
        dp1[v] += w[v];
        if (pai[v] != -1) {
            dp0[pai[v]] += max(dp0[v], dp1[v]);     // pai fora: filho livre
            dp1[pai[v]] += dp0[v];                  // pai dentro: filho fora
        }
    }
    return max(dp0[0], dp1[0]);
}

// (2) Emparelhamento máximo (CSES Tree Matching): maior número de arestas
//     sem vértices em comum. livre[v] = melhor na subárvore com v ainda
//     disponível; usado[v] = melhor com v já emparelhado a um filho.
int emparelhamento_arvore(const vector<vi>& adj) {
    int n = sz(adj);
    vi ordem = {0}, pai(n, -1);
    for (int i = 0; i < sz(ordem); i++)
        for (int u : adj[ordem[i]])
            if (u != pai[ordem[i]]) pai[u] = ordem[i], ordem.push_back(u);
    vi livre(n, 0), usado(n, INT_MIN);
    for (int i = n - 1; i >= 0; i--) {
        int v = ordem[i];
        for (int u : adj[v]) {
            if (u == pai[v]) continue;
            int bu = max(livre[u], usado[u]);
            // v emparelha com u: u contribui livre[u] + 1 em vez de bu
            usado[v] = max(usado[v] + bu, livre[v] + livre[u] + 1);
            livre[v] += bu;
        }
    }
    return max(livre[0], usado[0]);
}
