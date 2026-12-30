// CSES 1674 (Subordinates): o chefe de cada funcionário 2..n é dado;
// para cada um, quantos subordinados (diretos ou não) ele tem: o tamanho
// da subárvore menos 1. Como o chefe pode ter número maior, usamos a
// ordem BFS a partir da raiz 1. O(n).
// Cole aqui a árvore da apostila (arvore.cpp):
#include "capitulos/08-arvores/codigos/arvore.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vi> adj(n);
    for (int i = 1; i < n; i++) {
        int b;
        cin >> b;
        b--;
        adj[b].push_back(i), adj[i].push_back(b);
    }
    Arvore T(adj, 0);
    for (int v = 0; v < n; v++) cout << T.tam[v] - 1 << " \n"[v == n - 1];
}
