// Decomposição heavy-light (HLD). Árvore 0..n-1 com raiz r.
// Cada vértice tem um filho pesado (o de maior subárvore); as cadeias de
// arestas pesadas ocupam trechos contíguos de pos[], e todo caminho
// cruza O(log n) cadeias. Construção O(n), sem recursão.
//   caminho(u, v, f): chama f(l, r) para os trechos [l, r] de pos[] que
//     formam o caminho u-v. Com valores nas ARESTAS, guarde o peso de
//     (pai[v], v) em pos[v] e passe arestas = true (pula o LCA).
//   subárvore de v: trecho [pos[v], pos[v] + tam[v] - 1].
// Com uma segment tree sobre pos[], consultas e atualizações em caminhos
// custam O(log^2 n).
struct HLD {
    int n;
    vi pai, prof, tam, pesado, topo, pos;
    HLD(const vector<vi>& adj, int r = 0)
        : n(sz(adj)), pai(n, -1), prof(n, 0), tam(n, 1), pesado(n, -1),
          topo(n), pos(n) {
        vi ordem = {r};                       // BFS: pais e profundidades
        for (int i = 0; i < sz(ordem); i++)
            for (int v : adj[ordem[i]])
                if (v != pai[ordem[i]])
                    pai[v] = ordem[i], prof[v] = prof[ordem[i]] + 1,
                    ordem.push_back(v);
        for (int i = n - 1; i > 0; i--) {     // tamanhos e filho pesado
            int v = ordem[i], p = pai[v];
            tam[p] += tam[v];
            if (pesado[p] == -1 || tam[v] > tam[pesado[p]]) pesado[p] = v;
        }
        int t = 0;
        vi pilha = {r};
        topo[r] = r;
        while (!pilha.empty()) {              // numera cadeia por cadeia
            int u = pilha.back();
            pilha.pop_back();
            for (int v = u; v != -1; v = pesado[v]) {
                pos[v] = t++;
                if (pesado[v] != -1) topo[pesado[v]] = topo[v];
                for (int w : adj[v])          // filhos leves começam cadeias
                    if (w != pai[v] && w != pesado[v])
                        topo[w] = w, pilha.push_back(w);
            }
        }
    }
    template <class F> void caminho(int u, int v, F f, bool arestas = false) {
        for (; topo[u] != topo[v]; u = pai[topo[u]]) {
            if (prof[topo[u]] < prof[topo[v]]) swap(u, v);
            f(pos[topo[u]], pos[u]);          // sobe a cadeia mais funda
        }
        if (prof[u] > prof[v]) swap(u, v);    // mesma cadeia: u é o LCA
        if (pos[u] + arestas <= pos[v]) f(pos[u] + arestas, pos[v]);
    }
    int lca(int u, int v) {
        for (; topo[u] != topo[v]; u = pai[topo[u]])
            if (prof[topo[u]] < prof[topo[v]]) swap(u, v);
        return prof[u] < prof[v] ? u : v;
    }
};
