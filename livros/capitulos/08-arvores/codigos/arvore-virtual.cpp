// Árvore virtual (auxiliar): dados k vértices de uma árvore, constrói a
// árvore com eles e os LCAs de pares, ligando cada um ao ancestral mais
// próximo do conjunto (no máximo 2k - 1 nós). O(k log n) por construção.
// constroi devolve {vs, pai}: vs em ordem de tin (vs[0] é a raiz) e
// pai[i] = índice do pai de vs[i] (-1 para a raiz). Aresta i: comprimento
// prof[vs[i]] - prof[vs[pai[i]]]. Usa lca.cpp e euler-tour.cpp.
#include "lca.cpp"
#include "euler-tour.cpp"
struct ArvoreVirtual {
    LCA L;
    EulerTour E;
    ArvoreVirtual(const vector<vi>& adj, int r = 0) : L(adj, r), E(adj, r) {}
    bool antes(int a, int b) { return E.tin[a] < E.tin[b]; }
    int indice(const vi& vs, int v) {           // posição de v em vs
        return lower_bound(all(vs), v,
                   [&](int a, int b) { return antes(a, b); }) - vs.begin();
    }
    pair<vi, vi> constroi(vi vs) {
        auto cmp = [&](int a, int b) { return antes(a, b); };
        sort(all(vs), cmp);
        for (int i = 0, k = sz(vs); i + 1 < k; i++)
            vs.push_back(L.lca(vs[i], vs[i + 1]));  // fecha sob LCA
        sort(all(vs), cmp);
        vs.erase(unique(all(vs)), vs.end());
        vi pai(sz(vs), -1);
        for (int i = 1; i < sz(vs); i++)            // pai = lca com o anterior
            pai[i] = indice(vs, L.lca(vs[i - 1], vs[i]));
        return {vs, pai};
    }
};
