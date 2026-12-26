// Block-cut tree (árvore bloco-vértice) enraizada, para perguntas "todo
// caminho de a até b passa por c?" (CSES Forbidden Cities). Nós 0..n-1
// são os vértices e n+i é o bloco i de Pontes (pontes.cpp, já resolvido).
// Construção O(n + m); consulta O(log n), sem LCA: c separa a de b se e
// somente se a e b ficam em lados diferentes de c na árvore.
// comp_2ac: componentes 2-aresta-conexas (base da árvore de pontes).
#include "pontes.cpp"
struct BlockCut {
    vector<vi> t, filhos;
    vi tin, tout, raiz;                 // pré-ordem e raiz da componente
    BlockCut(Pontes& g) : t(g.arvore_blocos()) {
        int N = sz(t), cont = 0;
        tin.assign(N, -1), tout.assign(N, 0), raiz.assign(N, 0);
        filhos.assign(N, {});
        vi pos(N, 0), pai(N, -1);
        for (int r = 0; r < N; r++) {
            if (tin[r] != -1) continue;
            vi st = {r};
            tin[r] = cont++, raiz[r] = r;
            while (!st.empty()) {           // DFS iterativa
                int u = st.back();
                if (pos[u] == sz(t[u])) {
                    tout[u] = cont, st.pop_back();
                    continue;
                }
                int v = t[u][pos[u]++];
                if (v == pai[u]) continue;
                pai[v] = u, raiz[v] = r, tin[v] = cont++;
                filhos[u].push_back(v), st.push_back(v);
            }
        }
    }
    bool anc(int u, int v) { return tin[u] <= tin[v] && tin[v] < tout[u]; }
    // lado de x quando c sai: o filho de c cuja subárvore contém x, ou -1
    int lado(int c, int x) {
        if (!anc(c, x)) return -1;
        auto& f = filhos[c];            // em ordem crescente de tin
        int i = upper_bound(all(f), tin[x],
                    [&](int val, int y) { return val < tin[y]; }) - f.begin();
        return f[i - 1];
    }
    // existe caminho de a até b que não passa pelo vértice c?
    bool evita(int a, int b, int c) {
        if (a == c || b == c || raiz[a] != raiz[b]) return false;
        return lado(c, a) == lado(c, b);
    }
};
// rótulo da componente 2-aresta-conexa de cada vértice: BFS sem pontes.
// As pontes ligam essas componentes numa floresta (a árvore de pontes).
vi comp_2ac(Pontes& g) {
    vi comp(g.n, -1);
    for (int s = 0, k = 0; s < g.n; s++) {
        if (comp[s] != -1) continue;
        vi fila = {s};
        comp[s] = k;
        for (int i = 0; i < sz(fila); i++)
            for (auto [v, id] : g.adj[fila[i]])
                if (!g.ponte[id] && comp[v] == -1)
                    comp[v] = k, fila.push_back(v);
        k++;
    }
    return comp;
}
