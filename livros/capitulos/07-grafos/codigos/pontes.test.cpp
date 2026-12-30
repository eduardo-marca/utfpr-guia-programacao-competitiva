#include "pontes.cpp"
int componentes(int n, const vector<pii>& es, int sem_v, int sem_e) {
    vi p(n); iota(all(p), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < sz(es); i++) {
        auto [u, v] = es[i];
        if (i == sem_e || u == sem_v || v == sem_v) continue;
        p[f(u)] = f(v);
    }
    int c = 0;
    for (int v = 0; v < n; v++) if (v != sem_v && f(v) == v) c++;
    return c;
}
int main() {
    mt19937 rng(223);
    for (int t = 0; t < 600; t++) {
        int n = 1 + rng() % 7, m = rng() % 9;
        Pontes g(n);
        vector<pii> es;
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            if (u == v) { i--; if (n == 1) break; continue; }
            g.add(u, v), es.push_back({u, v});
        }
        m = sz(es);
        g.resolve();
        int base = componentes(n, es, -1, -1);
        for (int i = 0; i < m; i++)
            assert(g.ponte[i] == (componentes(n, es, -1, i) > base));
        for (int v = 0; v < n; v++) {
            // v é articulação se removê-lo aumenta as componentes (sem contar v)
            int sem = componentes(n, es, v, -1);
            bool isolado = true;
            for (auto [a, b] : es) if (a == v || b == v) isolado = false;
            int esperado_base = base - (isolado ? 1 : 0);
            assert(g.articulacao[v] == (sem > esperado_base));
        }
        // blocos: duas arestas no mesmo bloco <=> estão num ciclo simples comum
        vi bloco(m, -1);
        for (int b = 0; b < sz(g.blocos); b++) for (int e : g.blocos[b]) {
            assert(bloco[e] == -1);
            bloco[e] = b;
        }
        for (int e = 0; e < m; e++) assert(bloco[e] != -1);
        vector<vector<bool>> junto(m, vector<bool>(m, false));
        for (int e = 0; e < m; e++) junto[e][e] = true;
        for (int S = 1; S < (1 << m); S++) {        // S é um ciclo simples?
            vi grau(n, 0);
            vi p(n); iota(all(p), 0);
            function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
            for (int i = 0; i < m; i++) if (S >> i & 1)
                grau[es[i].first]++, grau[es[i].second]++, p[f(es[i].first)] = f(es[i].second);
            bool ok = true;
            int raiz = -1;
            for (int v = 0; v < n; v++) if (grau[v]) {
                if (grau[v] != 2) ok = false;
                if (raiz == -1) raiz = f(v);
                else if (f(v) != raiz) ok = false;
            }
            if (!ok) continue;
            for (int i = 0; i < m; i++) for (int j = 0; j < m; j++)
                if ((S >> i & 1) && (S >> j & 1)) junto[i][j] = true;
        }
        // fecho transitivo (a relação "ciclo comum" já é de equivalência
        // nos blocos, mas o fecho não muda nada se for)
        for (int i = 0; i < m; i++) for (int j = 0; j < m; j++)
            assert((bloco[i] == bloco[j]) == junto[i][j]);
        // árvore bloco-vértice é uma floresta: arestas = nós - componentes
        auto tr = g.arvore_blocos();
        int N = sz(tr), E = 0;
        vector<pii> te;
        for (int u = 0; u < N; u++) for (int v : tr[u]) if (u < v) E++, te.push_back({u, v});
        assert(E == N - componentes(N, te, -1, -1));
    }
}
