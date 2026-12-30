#include "hall.cpp"
#include "kuhn.cpp"
int main() {
    assert(emparelhamento_hall({3, 3, 3, 12}) == 3);        // texto
    mt19937 rng(11);
    int sim = 0, nao = 0;
    for (int t = 0; t < 4000; t++) {
        int nl = rng() % 8 + 1, nr = rng() % 8 + 1;
        vector<vi> adj(nl);
        vll viz(nl, 0);
        for (int u = 0; u < nl; u++) for (int v = 0; v < nr; v++)
            if (rng() % 3 == 0) adj[u].push_back(v), viz[u] |= 1LL << v;
        assert(Kuhn(nl, nr, adj).resolve() == emparelhamento_hall(viz));
        // tipos
        int T = rng() % 4 + 1;
        vll q(T), ac(1 << T, 0);
        vi tipo;
        for (int i = 0; i < T; i++) {
            q[i] = rng() % 4;
            for (int k = 0; k < q[i]; k++) tipo.push_back(i);
        }
        vector<vi> g;
        for (int p = rng() % 8; p--;) {
            int m = rng() % (1 << T);
            ac[m]++;
            g.push_back({});
            for (int i = 0; i < sz(tipo); i++) if (m >> tipo[i] & 1) g.back().push_back(i);
        }
        bool ok = Kuhn(sz(g), sz(tipo), g).resolve() == sz(g);
        assert(todos_atendidos(q, ac) == ok);
        (ok ? sim : nao)++;
    }
    assert(sim > 100 && nao > 100);
}
