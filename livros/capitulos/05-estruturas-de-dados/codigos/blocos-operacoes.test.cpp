#include "blocos-operacoes.cpp"
int main() {
    mt19937 rng(21);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 40 + 1;
        vector<vi> adj(n);
        for (int v = 1; v < n; v++) {
            int p = rng() % v;
            adj[p].push_back(v), adj[v].push_back(p);
        }
        VermelhoProximo x(adj);
        assert(x.consulta(0) == n);
        vector<bool> verm(n);
        for (int q = 0; q < 60; q++) {
            int v = rng() % n;
            if (rng() % 2) { x.pintar(v), verm[v] = true; continue; }
            vi d(n, -1), fila = {v};
            d[v] = 0;
            int r = n;
            for (int i = 0; i < sz(fila); i++) {
                int u = fila[i];
                if (verm[u]) { r = d[u]; break; }
                for (int w : adj[u]) if (d[w] < 0) d[w] = d[u] + 1, fila.push_back(w);
            }
            assert(x.consulta(v) == r);
        }
    }
}
