// CSES 1688 (Company Queries II): o chefe de cada funcionário 2..n é
// dado; para cada consulta a b, o menor chefe comum (um funcionário é
// chefe de si mesmo para esse fim): o LCA. O((n + q) log n).
// Cole aqui o LCA da apostila (lca.cpp):
#include "capitulos/08-arvores/codigos/lca.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<vi> adj(n);
    for (int i = 1; i < n; i++) {
        int b;
        cin >> b;
        b--;
        adj[b].push_back(i), adj[i].push_back(b);
    }
    LCA L(adj, 0);
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << L.lca(a - 1, b - 1) + 1 << '\n';
    }
}
