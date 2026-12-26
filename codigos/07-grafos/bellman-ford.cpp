// Bellman-Ford: menores distâncias a partir de s com pesos quaisquer.
// arestas = lista de {u, v, peso}; vértices 0..n-1. O(n m).
// dist[v] = INF se inalcançável, -INF se pode ser tão pequeno quanto se
// queira (v é alcançável a partir de um ciclo negativo alcançável de s).
const ll INF = LLONG_MAX / 4;

vll bellman_ford(int n, const vector<tuple<int, int, ll>>& arestas, int s) {
    vll dist(n, INF);
    dist[s] = 0;
    for (int it = 0; it < n - 1; it++)          // n-1 rodadas bastam
        for (auto [u, v, w] : arestas)
            if (dist[u] != INF && dist[u] + w < dist[v]) dist[v] = dist[u] + w;
    for (int it = 0; it < n; it++)              // propaga o -INF
        for (auto [u, v, w] : arestas)
            if (dist[u] != INF && (dist[u] == -INF || dist[u] + w < dist[v]))
                dist[v] = -INF;
    return dist;
}

// Algum ciclo negativo (em qualquer parte do grafo), como lista de
// vértices na ordem do ciclo; vazio se não houver. O(n m).
vi ciclo_negativo(int n, const vector<tuple<int, int, ll>>& arestas) {
    vll dist(n, 0);                             // como uma origem virtual
    vi pai(n, -1);
    int x = -1;
    for (int it = 0; it < n; it++) {
        x = -1;
        for (auto [u, v, w] : arestas)
            if (dist[u] + w < dist[v]) dist[v] = dist[u] + w, pai[v] = u, x = v;
    }
    if (x == -1) return {};                     // n-ésima rodada sem mudança
    for (int i = 0; i < n; i++) x = pai[x];     // garante que x está no ciclo
    vi ciclo = {x};
    for (int v = pai[x]; v != x; v = pai[v]) ciclo.push_back(v);
    reverse(all(ciclo));
    return ciclo;
}
