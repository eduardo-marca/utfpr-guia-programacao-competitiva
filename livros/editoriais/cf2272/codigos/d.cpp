#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int k;
        cin >> k;
        // Centro da estrela: (árvore, vértice). Se todas as árvores têm um
        // só vértice, qualquer uma serve, e fica (1, 1).
        int arvore = 1, centro = 1;
        for (int i = 1; i <= k; i++) {
            int n;
            cin >> n;
            vector<int> grau(n + 1);
            vector<pair<int, int>> arestas(n - 1);
            for (auto& [u, v] : arestas) {
                cin >> u >> v;
                grau[u]++;
                grau[v]++;
            }
            // O vizinho de uma folha pode ficar fora de um conjunto máximo.
            for (auto [u, v] : arestas) {
                if (grau[u] == 1) arvore = i, centro = v;
                else if (grau[v] == 1) arvore = i, centro = u;
            }
        }
        for (int i = 1; i <= k; i++)
            if (i != arvore)
                cout << i << " 1 " << arvore << ' ' << centro << '\n';
    }
}
