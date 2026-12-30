#include "kuhn.cpp"
#include "konig.cpp"
int main() {
    mt19937 rng(251);
    for (int t = 0; t < 600; t++) {
        int nl = 1 + rng() % 7, nr = 1 + rng() % 7, m = rng() % 20;
        vector<vi> adj(nl);
        vector<pii> es;
        for (int i = 0; i < m; i++) {
            int u = rng() % nl, v = rng() % nr;
            adj[u].push_back(v), es.push_back({u, v});
        }
        // força bruta: DP em máscara da direita
        vi dp(1 << nr, -1);
        dp[0] = 0;
        int best = 0;
        for (int u = 0; u < nl; u++) {
            vi nd = dp;
            for (int S = 0; S < (1 << nr); S++) if (dp[S] >= 0)
                for (int v : adj[u]) if (!(S >> v & 1)) nd[S | 1 << v] = max(nd[S | 1 << v], dp[S] + 1);
            dp = nd;
        }
        for (int x : dp) best = max(best, x);
        Kuhn k(nl, nr, adj);
        HopcroftKarp hk(nl, nr, adj);
        assert(k.resolve() == best && hk.resolve() == best);
        for (int u = 0; u < nl; u++) if (hk.par_esq[u] != -1) {
            assert(hk.par_dir[hk.par_esq[u]] == u);
            assert(find(all(adj[u]), hk.par_esq[u]) != adj[u].end());
        }
        auto [ce, cd] = cobertura_minima(nl, nr, adj);
        int tam = 0;
        for (bool b : ce) tam += b;
        for (bool b : cd) tam += b;
        assert(tam == best);
        for (auto [u, v] : es) assert(ce[u] || cd[v]);
    }
    // cobertura de DAG por caminhos
    for (int t = 0; t < 400; t++) {
        int n = 1 + rng() % 7;
        vi perm(n); iota(all(perm), 0); shuffle(all(perm), rng);
        vector<pii> es;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
            if (rng() % 3 == 0) es.push_back({perm[i], perm[j]});
        set<pii> E(all(es));
        // força bruta: escolher sucessor de cada vértice (ou nenhum)
        int best = n;
        vi suc(n, -1);
        function<void(int, vector<bool>&)> go = [&](int v, vector<bool>& usado) {
            if (v == n) {
                int c = n;
                for (int x : suc) if (x != -1) c--;
                best = min(best, c);
                return;
            }
            suc[v] = -1, go(v + 1, usado);
            for (int w = 0; w < n; w++) if (!usado[w] && E.count({v, w})) {
                usado[w] = true, suc[v] = w, go(v + 1, usado), usado[w] = false;
            }
            suc[v] = -1;
        };
        vector<bool> usado(n, false);
        go(0, usado);
        auto cs = cobertura_caminhos(n, es);
        assert(sz(cs) == best);
        vector<bool> visto(n, false);
        for (auto& c : cs) for (int i = 0; i < sz(c); i++) {
            assert(!visto[c[i]]); visto[c[i]] = true;
            if (i + 1 < sz(c)) assert(E.count({c[i], c[i + 1]}));
        }
        for (bool b : visto) assert(b);
    }
}
