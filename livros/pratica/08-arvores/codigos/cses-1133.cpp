// CSES 1133 (Tree Distances II): para cada vértice, a soma das
// distâncias a todos os outros. Rerooting: res[filho] = res[pai]
// - tam[filho] + (n - tam[filho]). O(n).
// Cole aqui o rerooting da apostila (rerooting.cpp):
#include "capitulos/08-arvores/codigos/rerooting.cpp"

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
    vll r = soma_distancias(adj);
    for (int v = 0; v < n; v++) cout << r[v] << " \n"[v == n - 1];
}
