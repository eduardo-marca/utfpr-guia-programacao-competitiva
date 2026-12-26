// Variações de Dijkstra (pesos não negativos; adj[u] = lista de {v, peso}).

// (1) Os k menores comprimentos de caminhos (não necessariamente simples)
//     de s até t. Cada vértice pode ser retirado da fila até k vezes.
//     O(k (n + m) log(k m)).
vll k_menores(const vector<vector<pair<int, ll>>>& adj, int s, int t, int k) {
    vi vezes(sz(adj), 0);
    vll res;
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    pq.push({0, s});
    while (!pq.empty() && sz(res) < k) {
        auto [d, u] = pq.top();
        pq.pop();
        if (vezes[u] == k) continue;
        vezes[u]++;
        if (u == t) res.push_back(d);
        for (auto [v, w] : adj[u])
            if (vezes[v] < k) pq.push({d + w, v});
    }
    return res;
}

// (2) Grafo em camadas (CSES Flight Discount): menor custo de s a t
//     podendo usar UM cupom que divide o preço de uma aresta por 2.
//     Estado = (vértice, cupom já usado?); 2n estados.
ll com_cupom(const vector<vector<pair<int, ll>>>& adj, int s, int t) {
    int n = sz(adj);
    vector<array<ll, 2>> dist(n, {LLONG_MAX, LLONG_MAX});
    priority_queue<tuple<ll, int, int>, vector<tuple<ll, int, int>>,
                   greater<>> pq;            // {dist, vértice, usou}
    dist[s][0] = 0, pq.push({0, s, 0});
    while (!pq.empty()) {
        auto [d, u, c] = pq.top();
        pq.pop();
        if (d > dist[u][c]) continue;
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v][c]) dist[v][c] = d + w, pq.push({d + w, v, c});
            if (c == 0 && d + w / 2 < dist[v][1])   // usa o cupom agora
                dist[v][1] = d + w / 2, pq.push({d + w / 2, v, 1});
        }
    }
    return min(dist[t][0], dist[t][1]);
}
