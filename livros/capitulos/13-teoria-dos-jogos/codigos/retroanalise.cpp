// Jogo num grafo dirigido (pode ter ciclos): uma ficha está num vértice
// e o jogador da vez a move por uma aresta; quem não pode mover perde.
// Retroanálise: parte das posições terminais e propaga para trás.
// res[v] = 1 (vitória de quem joga), -1 (derrota) ou 0 (empate: o jogo
// pode durar para sempre). O(n + m).
vi retroanalise(int n, const vector<vi>& adj) {
    vector<vi> rev(n);
    vi grau(n), res(n, 0);
    queue<int> q;
    for (int v = 0; v < n; v++) {
        grau[v] = sz(adj[v]);
        for (int u : adj[v]) rev[u].push_back(v);
        if (grau[v] == 0) res[v] = -1, q.push(v);    // sem jogada: derrota
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : rev[u]) {                      // v pode jogar para u
            if (res[v] != 0) continue;
            if (res[u] == -1) res[v] = 1, q.push(v);    // leva a derrota
            else if (--grau[v] == 0) res[v] = -1, q.push(v);  // só vitórias
        }
    }
    return res;
}
