// Final 2022 F (Favorite Tree): a segunda árvore aparece como um pedaço
// conexo da primeira? DP com emparelhamento de filhos. n, m <= 100.
// Cole aqui o emparelhamento e a DP da apostila (kuhn.cpp,
// subarvore-isomorfa.cpp):
#include "capitulos/08-arvores/codigos/subarvore-isomorfa.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    auto le = []() {
        int n;
        cin >> n;
        vector<vi> adj(n);
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            adj[u - 1].push_back(v - 1), adj[v - 1].push_back(u - 1);
        }
        return adj;
    };
    vector<vi> g = le(), p = le();
    cout << (SubarvoreIsomorfa(g, p).existe() ? 'Y' : 'N') << '\n';
}
