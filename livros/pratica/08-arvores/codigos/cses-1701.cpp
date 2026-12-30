// Tree Isomorphism II: hash com raiz no centro. O(n) por teste.
// Cole aqui o isomorfismo.cpp da apostila (com arvore.cpp).
#include "capitulos/08-arvores/codigos/isomorfismo.cpp"

int main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vi> g[2];
        for (auto& adj : g) {
            adj.resize(n);
            for (int i = 1, a, b; i < n; i++) {
                cin >> a >> b, a--, b--;
                adj[a].push_back(b), adj[b].push_back(a);
            }
        }
        cout << (hash_livre(g[0]) == hash_livre(g[1]) ? "YES" : "NO") << "\n";
    }
}
