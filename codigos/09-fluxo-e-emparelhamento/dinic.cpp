// Fluxo máximo com Dinic: BFS monta o grafo de níveis e DFS envia um
// fluxo bloqueante. O(V^2 E) em geral; O(E sqrt V) com capacidades
// unitárias (emparelhamento bipartido). Vértices 0..n-1.
struct Dinic {
    struct Aresta { int to; ll cap, orig; };
    vector<Aresta> e;                   // e[i ^ 1] é a reversa de e[i]
    vector<vi> g;
    vi nivel, ptr;
    Dinic(int n) : g(n), nivel(n), ptr(n) {}
    int add(int u, int v, ll cap) {     // devolve o id da aresta
        g[u].push_back(sz(e)), e.push_back({v, cap, cap});
        g[v].push_back(sz(e)), e.push_back({u, 0, 0});
        return sz(e) - 2;
    }
    bool bfs(int s, int t) {
        fill(all(nivel), -1);
        nivel[s] = 0;
        vi fila = {s};
        for (int i = 0; i < sz(fila); i++)
            for (int id : g[fila[i]])
                if (e[id].cap > 0 && nivel[e[id].to] == -1)
                    nivel[e[id].to] = nivel[fila[i]] + 1,
                    fila.push_back(e[id].to);
        return nivel[t] != -1;
    }
    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        for (int& i = ptr[u]; i < sz(g[u]); i++) {  // ptr: não repete arestas
            Aresta& a = e[g[u][i]];
            if (a.cap > 0 && nivel[a.to] == nivel[u] + 1) {
                ll r = dfs(a.to, t, min(f, a.cap));
                if (r > 0) {
                    a.cap -= r, e[g[u][i] ^ 1].cap += r;
                    return r;
                }
            }
        }
        return 0;
    }
    ll maxflow(int s, int t) {
        ll fluxo = 0;
        while (bfs(s, t)) {
            fill(all(ptr), 0);
            while (ll f = dfs(s, t, LLONG_MAX)) fluxo += f;
        }
        return fluxo;
    }
    ll fluxo_em(int id) { return e[id].orig - e[id].cap; }
    // depois de maxflow: lado S do corte mínimo (alcançáveis de s no
    // residual). As arestas de S para fora de S formam o corte.
    vector<bool> lado_s(int s) {
        bfs(s, s);
        vector<bool> r(sz(g));
        for (int v = 0; v < sz(g); v++) r[v] = nivel[v] != -1;
        return r;
    }
};
