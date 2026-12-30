// CSES 1131 (Tree Diameter): o maior número de arestas num caminho da
// árvore. Duas BFS: a mais distante de qualquer vértice é ponta de um
// diâmetro. O(n).
// Cole aqui a árvore da apostila (arvore.cpp):
#include "capitulos/08-arvores/codigos/arvore.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vi> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    cout << sz(diametro(adj)) - 1 << '\n';
}
