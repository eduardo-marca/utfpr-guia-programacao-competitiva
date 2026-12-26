// Binary lifting com agregação no caminho: maior peso de aresta no
// caminho entre a e b. Árvore ponderada 0..n-1, adj[u] = {v, peso}.
// O(n log n) de pré-processamento, O(log n) por consulta.
// Para soma ou mínimo, troque max e o neutro (LLONG_MIN).
struct LCAPeso {
    int LOG = 1;
    vi prof;
    vector<vi> up;
    vector<vll> mx;             // mx[j][v]: maior peso nos 2^j passos acima
    LCAPeso(const vector<vector<pair<int, ll>>>& adj, int r = 0)
        : prof(sz(adj), 0) {
        int n = sz(adj);
        while ((1 << LOG) < n) LOG++;
        up.assign(LOG, vi(n, r)), mx.assign(LOG, vll(n, LLONG_MIN));
        vi fila = {r};
        vector<bool> vis(n, false);
        vis[r] = true;
        for (int i = 0; i < sz(fila); i++)
            for (auto [v, w] : adj[fila[i]])
                if (!vis[v]) {
                    vis[v] = true, up[0][v] = fila[i], mx[0][v] = w;
                    prof[v] = prof[fila[i]] + 1, fila.push_back(v);
                }
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++) {
                up[j][v] = up[j - 1][up[j - 1][v]];
                mx[j][v] = max(mx[j - 1][v], mx[j - 1][up[j - 1][v]]);
            }
    }
    ll maior(int a, int b) {                    // maior aresta de a até b
        ll r = LLONG_MIN;
        if (prof[a] < prof[b]) swap(a, b);
        for (int j = LOG - 1; j >= 0; j--)
            if (prof[a] - (1 << j) >= prof[b]) r = max(r, mx[j][a]), a = up[j][a];
        if (a == b) return r;
        for (int j = LOG - 1; j >= 0; j--)
            if (up[j][a] != up[j][b]) {
                r = max({r, mx[j][a], mx[j][b]});
                a = up[j][a], b = up[j][b];
            }
        return max({r, mx[0][a], mx[0][b]});
    }
};
