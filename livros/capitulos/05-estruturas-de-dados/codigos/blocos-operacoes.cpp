// Blocos de raiz sobre as OPERAÇÕES (Xenia and Tree, CF 342E): numa
// árvore, pintar(v) deixa v vermelho e consulta(v) dá a distância de v
// ao vermelho mais próximo (n se não há). Os B últimos pintados ficam
// numa lista de pendentes; quando ela enche, uma BFS refaz a resposta de
// todos os vértices. O(n log n + q (B + n / B)), com B perto de raiz(n).
// Requer lca-rmq.cpp (distância entre dois vértices em O(1)).
#include "../../08-arvores/codigos/lca-rmq.cpp"

struct VermelhoProximo {
    const vector<vi>& adj;
    LCARMQ l;
    int B;
    vi base, pend;       // base[v]: resposta sem contar os pendentes
    VermelhoProximo(const vector<vi>& adj)
        : adj(adj), l(adj), B(max(1, (int)sqrt(sz(adj)))),
          base(sz(adj), sz(adj)) {}
    int dist(int a, int b) {
        return l.prof[a] + l.prof[b] - 2 * l.prof[l.lca(a, b)];
    }
    void refaz() {                       // BFS a partir dos pendentes
        for (int v : pend) base[v] = 0;
        for (int i = 0; i < sz(pend); i++) {
            int u = pend[i];
            for (int v : adj[u])
                if (base[v] > base[u] + 1)
                    base[v] = base[u] + 1, pend.push_back(v);
        }
        pend.clear();
    }
    void pintar(int v) {
        pend.push_back(v);
        if (sz(pend) >= B) refaz();
    }
    int consulta(int v) {
        int r = base[v];
        for (int p : pend) r = min(r, dist(v, p));
        return r;
    }
};
