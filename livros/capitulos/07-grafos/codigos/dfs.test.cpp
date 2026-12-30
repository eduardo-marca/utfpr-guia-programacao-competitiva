#include "dfs.cpp"
#include "topologica.cpp"
int main() {
    mt19937 rng(89);
    for (int t = 0; t < 400; t++) {
        int n = 1 + rng() % 8, m = rng() % 12;
        vector<pii> e;
        vector<vi> und(n), dir(n);
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            e.push_back({u, v});
            und[u].push_back(v), und[v].push_back(u), dir[u].push_back(v);
        }
        // fecho transitivo para referência
        vector<vector<bool>> r(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) r[i][i] = true;
        for (auto [u, v] : e) r[u][v] = r[v][u] = true;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (r[i][k] && r[k][j]) r[i][j] = true;
        DFS d(und);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            assert((d.comp[i] == d.comp[j]) == r[i][j]);
        for (int i = 0; i < n; i++) assert(d.tin[i] < d.tout[i]);
        vi o = dfs_iterativa(und, 0);
        for (int v = 0; v < n; v++) assert(count(all(o), v) == (int)r[0][v]);
        // bipartição por força bruta
        bool bip = false;
        for (int mk = 0; mk < (1 << n) && !bip; mk++) {
            bool ok = true;
            for (auto [u, v] : e) if ((mk >> u & 1) == (mk >> v & 1)) ok = false;
            bip = ok;
        }
        vi cor = bipartido(und);
        assert(bip == !cor.empty());
        if (bip) for (auto [u, v] : e) assert(cor[u] != cor[v]);
        // ciclo dirigido: existe sse algum vértice alcança a si mesmo por >= 1 aresta
        vector<vector<bool>> rd(n, vector<bool>(n, false));
        for (auto [u, v] : e) rd[u][v] = true;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (rd[i][k] && rd[k][j]) rd[i][j] = true;
        bool ciclo = false;
        for (int i = 0; i < n; i++) ciclo |= rd[i][i];
        assert(tem_ciclo(dir) == ciclo);
        vi k = kahn(dir);
        assert(k.empty() == ciclo);
        if (!ciclo) {
            vi tdfs = topologica_dfs(dir);
            for (vi ord : {k, tdfs}) {
                vi pos(n);
                for (int i = 0; i < n; i++) pos[ord[i]] = i;
                for (auto [u, v] : e) assert(pos[u] < pos[v]);
            }
            int s = rng() % n;
            auto [maior, cnt] = dp_dag(dir, s, 1000000007);
            // referência por memorização simples
            vector<ll> c2(n, -1);
            function<ll(int)> caminhos = [&](int v) -> ll {   // de s até v
                if (c2[v] != -1) return c2[v];
                ll x = v == s;
                for (auto [a, b] : e) if (b == v) x += caminhos(a);
                return c2[v] = x;
            };
            vi l2(n, -1);
            function<int(int)> longo = [&](int v) -> int {
                if (l2[v] != -1) return l2[v];
                int x = 0;
                for (auto [a, b] : e) if (b == v) x = max(x, longo(a) + 1);
                return l2[v] = x;
            };
            for (int v = 0; v < n; v++) assert(cnt[v] == caminhos(v) && maior[v] == longo(v));
        }
    }
}
