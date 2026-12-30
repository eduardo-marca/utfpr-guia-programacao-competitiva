// Teorema de Kirchhoff (matriz-árvore), módulo primo P. O(n^3).
// arvores_geradoras: nº de árvores geradoras de um multigrafo não
// dirigido (vértices 0..n-1): determinante do laplaciano L = D - A sem a
// última linha e coluna. Arestas paralelas contam separadamente; laços
// não contam. Grafo desconexo: 0.
// arborescências: grafo dirigido; nº de árvores geradoras com raiz r e
// arcos apontando para longe dela: L = D_entrada - A sem a linha e a
// coluna r. Usa gauss-mod.cpp.
#include "gauss-mod.cpp"
ll arvores_geradoras(int n, const vector<pii>& es, ll P) {
    vector<vll> L(n - 1, vll(n - 1, 0));
    auto soma = [&](int i, int j, ll v) {
        if (i < n - 1 && j < n - 1) L[i][j] = (L[i][j] + v + P) % P;
    };
    for (auto [u, v] : es) if (u != v) {
        soma(u, u, 1), soma(v, v, 1), soma(u, v, -1), soma(v, u, -1);
    }
    if (n == 1) return 1;
    return GaussMod(P).determinante(L);
}
ll arborescencias(int n, const vector<pii>& arcos, int r, ll P) {
    if (n == 1) return 1;
    auto id = [&](int v) { return v < r ? v : v - 1; };    // pula r
    vector<vll> L(n - 1, vll(n - 1, 0));
    for (auto [u, v] : arcos) if (u != v && v != r) {       // arco u -> v
        L[id(v)][id(v)] = (L[id(v)][id(v)] + 1) % P;
        if (u != r) L[id(u)][id(v)] = (L[id(u)][id(v)] + P - 1) % P;
    }
    return GaussMod(P).determinante(L);
}
