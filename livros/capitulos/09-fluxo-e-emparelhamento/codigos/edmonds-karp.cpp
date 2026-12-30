// Fluxo máximo com Edmonds-Karp (Ford-Fulkerson com BFS): repete o
// caminho aumentante com menos arestas no grafo residual.
// O(V E^2). Vértices 0..n-1; add(u, v, cap) cria a aresta e a reversa.
struct EdmondsKarp {
    struct Aresta { int to; ll cap; };
    vector<Aresta> e;                   // e[i ^ 1] é a reversa de e[i]
    vector<vi> g;
    EdmondsKarp(int n) : g(n) {}
    void add(int u, int v, ll cap) {
        g[u].push_back(sz(e)), e.push_back({v, cap});
        g[v].push_back(sz(e)), e.push_back({u, 0});
    }
    ll maxflow(int s, int t) {
        ll fluxo = 0;
        while (true) {
            vi ant(sz(g), -1);          // aresta usada para chegar
            vi fila = {s};
            for (int i = 0; i < sz(fila) && ant[t] == -1; i++)
                for (int id : g[fila[i]]) {
                    int v = e[id].to;
                    if (e[id].cap > 0 && ant[v] == -1 && v != s)
                        ant[v] = id, fila.push_back(v);
                }
            if (ant[t] == -1) return fluxo;     // sem caminho aumentante
            ll gargalo = LLONG_MAX;
            for (int v = t; v != s; v = e[ant[v] ^ 1].to)
                gargalo = min(gargalo, e[ant[v]].cap);
            for (int v = t; v != s; v = e[ant[v] ^ 1].to)
                e[ant[v]].cap -= gargalo, e[ant[v] ^ 1].cap += gargalo;
            fluxo += gargalo;
        }
    }
};
