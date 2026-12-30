// Fluxo de custo mínimo (min-cost flow) por caminhos mínimos sucessivos.
// Vértices 0..n-1. Custos podem ser negativos, sem ciclos negativos.
// Potenciais (Johnson): um Bellman-Ford no início e, depois, Dijkstra
// com custos reduzidos, que nunca são negativos.
//   fluxo(s, t, lim): envia até lim unidades pelo caminho mais barato
//   a cada vez; devolve {fluxo, custo mínimo para esse fluxo}.
// O(V E + F E log V), com F = fluxo enviado.
struct MCMF {
    struct Aresta { int to; ll cap, custo; };
    const ll INF = LLONG_MAX / 4;
    int n;
    vector<Aresta> e;                   // e[i ^ 1] é a reversa de e[i]
    vector<vi> g;
    vll pot, dist;
    vi pai;                             // aresta que chegou em v
    MCMF(int n) : n(n), g(n), pot(n), dist(n), pai(n) {}
    int add(int u, int v, ll cap, ll custo) {
        g[u].push_back(sz(e)), e.push_back({v, cap, custo});
        g[v].push_back(sz(e)), e.push_back({u, 0, -custo});
        return sz(e) - 2;
    }
    bool dijkstra(int s, int t) {
        fill(all(dist), INF);
        dist[s] = 0;
        priority_queue<pll, vector<pll>, greater<pll>> pq;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            for (int id : g[u]) {
                const Aresta& a = e[id];
                ll nd = d + a.custo + pot[u] - pot[a.to];  // custo reduzido
                if (a.cap > 0 && nd < dist[a.to])
                    dist[a.to] = nd, pai[a.to] = id, pq.push({nd, a.to});
            }
        }
        return dist[t] < INF;
    }
    pair<ll, ll> fluxo(int s, int t, ll lim = LLONG_MAX) {
        fill(all(pot), INF);            // Bellman-Ford: potenciais iniciais
        pot[s] = 0;
        for (int it = 0, mudou = 1; it < n && mudou; it++) {
            mudou = 0;
            for (int u = 0; u < n; u++)
                if (pot[u] < INF)
                    for (int id : g[u]) {
                        ll nd = pot[u] + e[id].custo;
                        if (e[id].cap > 0 && nd < pot[e[id].to])
                            pot[e[id].to] = nd, mudou = 1;
                    }
        }
        ll f = 0, c = 0;
        while (f < lim && dijkstra(s, t)) {
            for (int v = 0; v < n; v++)
                if (dist[v] < INF) pot[v] += dist[v];
            ll a = lim - f;             // gargalo do caminho
            for (int v = t; v != s; v = e[pai[v] ^ 1].to)
                a = min(a, e[pai[v]].cap);
            for (int v = t; v != s; v = e[pai[v] ^ 1].to)
                e[pai[v]].cap -= a, e[pai[v] ^ 1].cap += a;
            f += a, c += a * (pot[t] - pot[s]);   // custo real do caminho
        }
        return {f, c};
    }
};
