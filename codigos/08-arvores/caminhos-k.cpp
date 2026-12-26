// Conta os caminhos (pares não ordenados de vértices) com exatamente k
// arestas numa árvore 0..n-1, por decomposição em centroides.
// Para cada centroide c, conta os caminhos que passam por c combinando
// as profundidades das subárvores de c, uma de cada vez. O(n log n).
ll caminhos_k(const vector<vi>& adj, int k) {
    int n = sz(adj);
    vi tam(n), pa(n), dep(n);
    vector<bool> rem(n, false);
    ll total = 0;
    auto bfs = [&](int r, int p0) {         // componente de r, sem p0
        vi ord = {r};
        pa[r] = p0, dep[r] = 1;             // dep: distância até p0
        for (int i = 0; i < sz(ord); i++)
            for (int w : adj[ord[i]])
                if (!rem[w] && w != pa[ord[i]])
                    pa[w] = ord[i], dep[w] = dep[ord[i]] + 1,
                    ord.push_back(w);
        return ord;
    };
    vi pilha = {0};                         // raízes de componentes
    while (!pilha.empty()) {
        int r = pilha.back();
        pilha.pop_back();
        vi ord = bfs(r, -1);
        for (int v : ord) tam[v] = 1;
        for (int i = sz(ord) - 1; i > 0; i--) tam[pa[ord[i]]] += tam[ord[i]];
        int c = r, tot = sz(ord);
        for (bool mudou = true; mudou;) {
            mudou = false;
            for (int w : adj[c])
                if (!rem[w] && w != pa[c] && 2 * tam[w] > tot) {
                    c = w, mudou = true;
                    break;
                }
        }
        rem[c] = true;
        vll cnt(min(tot, k) + 1, 0);        // cnt[d]: vértices à dist. d
        cnt[0] = 1;                         // o próprio c
        for (int w : adj[c]) {
            if (rem[w]) continue;
            vi sub = bfs(w, c);             // dep[v]: distância até c
            for (int v : sub)               // pares com as subárvores
                if (dep[v] <= k && k - dep[v] < sz(cnt))   // anteriores
                    total += cnt[k - dep[v]];
            for (int v : sub)
                if (dep[v] < sz(cnt)) cnt[dep[v]]++;
            pilha.push_back(w);
        }
    }
    return total;
}
