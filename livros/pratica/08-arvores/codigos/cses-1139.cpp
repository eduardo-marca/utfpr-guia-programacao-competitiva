// CSES 1139 (Distinct Colors): para cada vértice, o número de cores
// distintas na sua subárvore (raiz 1). Small to large. O(n log^2 n).
// Cole aqui o small to large da apostila (small-to-large.cpp):
#include "capitulos/08-arvores/codigos/small-to-large.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi cor(n);
    for (int& c : cor) cin >> c;
    vector<vi> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    vi r = cores_distintas(adj, cor);
    for (int v = 0; v < n; v++) cout << r[v] << " \n"[v == n - 1];
}
