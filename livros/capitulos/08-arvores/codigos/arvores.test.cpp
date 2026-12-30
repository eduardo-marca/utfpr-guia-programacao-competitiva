#include "arvore.cpp"
#include "euler-tour.cpp"
#include "lca.cpp"
#include "lca-rmq.cpp"
#include "rerooting.cpp"
#include "small-to-large.cpp"
#include "../../05-estruturas-de-dados/codigos/fenwick.cpp"
int main() {
    mt19937 rng(233);
    for (int t = 0; t < 400; t++) {
        int n = 1 + rng() % 40;
        vector<vi> adj(n);
        vi P(n, -1);
        for (int v = 1; v < n; v++) {
            int p = rng() % v;
            if (rng() % 3 == 0) p = v - 1;       // às vezes, caminhos longos
            adj[p].push_back(v), adj[v].push_back(p);
        }
        for (auto& l : adj) shuffle(all(l), rng);
        int r = rng() % n;
        vector<vi> D(n);
        for (int v = 0; v < n; v++) D[v] = distancias(adj, v);
        // Arvore enraizada em r
        Arvore A(adj, r);
        for (int v = 0; v < n; v++) {
            assert(A.prof[v] == D[r][v]);
            if (v != r) assert(D[r][A.pai[v]] == D[r][v] - 1 && D[A.pai[v]][v] == 1);
            int cnt = 0;                           // tamanho: w com v no caminho r-w
            for (int w = 0; w < n; w++) if (D[r][v] + D[v][w] == D[r][w]) cnt++;
            assert(A.tam[v] == cnt);
        }
        // diâmetro e centros
        int diam = 0;
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) diam = max(diam, D[u][v]);
        vi c = diametro(adj);
        assert(sz(c) - 1 == diam && D[c.front()][c.back()] == diam);
        for (int i = 0; i + 1 < sz(c); i++) assert(D[c[i]][c[i + 1]] == 1);
        int ecc_min = INT_MAX;
        vi ecc(n, 0);
        for (int v = 0; v < n; v++) { for (int w = 0; w < n; w++) ecc[v] = max(ecc[v], D[v][w]); ecc_min = min(ecc_min, ecc[v]); }
        vi cs = centros(adj), esp;
        for (int v = 0; v < n; v++) if (ecc[v] == ecc_min) esp.push_back(v);
        sort(all(cs));
        assert(cs == esp);
        // Euler tour, LCA
        EulerTour E(adj, r);
        LCA L(adj, r);
        LCARMQ R(adj, r);
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
            bool anc = D[r][u] + D[u][v] == D[r][v];
            assert(E.ancestral(u, v) == anc);
            int l = -1;                            // LCA bruto: ancestral comum mais fundo
            for (int w = 0; w < n; w++)
                if (D[r][w] + D[w][u] == D[r][u] && D[r][w] + D[w][v] == D[r][v] && (l == -1 || D[r][w] > D[r][l])) l = w;
            assert(L.lca(u, v) == l && R.lca(u, v) == l && L.dist(u, v) == D[u][v]);
        }
        for (int v = 0; v < n; v++) {
            int k = rng() % (D[r][v] + 1);
            int w = L.kth(v, k);
            assert(D[r][w] == D[r][v] - k && D[w][v] == k);
        }
        // soma em subárvore com Fenwick sobre o tour
        vll val(n);
        for (ll& x : val) x = rng() % 100;
        Fenwick F(n);
        for (int v = 0; v < n; v++) F.add(E.tin[v], val[v]);
        for (int v = 0; v < n; v++) {
            ll s = 0;
            for (int w = 0; w < n; w++) if (D[r][v] + D[v][w] == D[r][w]) s += val[w];
            assert(F.soma(E.tin[v], E.tout[v] - 1) == s);
        }
        // soma no caminho até a raiz: +val em tin, -val em tout
        Fenwick G(n + 1);
        for (int v = 0; v < n; v++) G.add(E.tin[v], val[v]), G.add(E.tout[v], -val[v]);
        for (int v = 0; v < n; v++) {
            ll s = 0;
            for (int w = 0; w < n; w++) if (D[r][w] + D[w][v] == D[r][v]) s += val[w];
            assert(G.soma(E.tin[v] + 1) == s);
        }
        // rerooting
        vll sd = soma_distancias(adj);
        vi ex = excentricidade(adj);
        for (int v = 0; v < n; v++) {
            ll s = 0;
            for (int w = 0; w < n; w++) s += D[v][w];
            assert(sd[v] == s && ex[v] == ecc[v]);
        }
        // small to large (raiz 0)
        vi cor(n);
        for (int& x : cor) x = rng() % 5;
        vi cd = cores_distintas(adj, cor);
        for (int v = 0; v < n; v++) {
            set<int> s;
            for (int w = 0; w < n; w++) if (D[0][v] + D[v][w] == D[0][w]) s.insert(cor[w]);
            assert(cd[v] == sz(s));
        }
    }
}
