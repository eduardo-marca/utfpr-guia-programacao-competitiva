// BFS: menores distâncias (em número de arestas) a partir de uma ou mais
// origens, num grafo não ponderado com vértices 0..n-1. O(n + m).
// dist[v] = -1 se v é inalcançável; pai[v] permite refazer o caminho.
struct BFS {
    vi dist, pai;
    BFS(const vector<vi>& adj, const vi& origens) {
        int n = sz(adj);
        dist.assign(n, -1), pai.assign(n, -1);
        queue<int> q;
        for (int s : origens) dist[s] = 0, q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u])
                if (dist[v] == -1) {           // primeira visita = menor dist.
                    dist[v] = dist[u] + 1, pai[v] = u;
                    q.push(v);
                }
        }
    }
    vi caminho(int t) {                        // origem -> t (vazio se inalc.)
        if (dist[t] == -1) return {};
        vi c;
        for (int v = t; v != -1; v = pai[v]) c.push_back(v);
        reverse(all(c));
        return c;
    }
};
