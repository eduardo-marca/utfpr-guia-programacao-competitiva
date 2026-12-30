// CSES 1668 (Building Teams): dividir em dois times sem amigos no mesmo
// time = colorir o grafo com 2 cores. O(n + m).
// Cole aqui a DFS da apostila (dfs.cpp):
#include "capitulos/07-grafos/codigos/dfs.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vi> adj(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    vi cor = bipartido(adj);
    if (cor.empty()) cout << "IMPOSSIBLE\n";
    else
        for (int i = 0; i < n; i++) cout << cor[i] + 1 << " \n"[i == n - 1];
}
