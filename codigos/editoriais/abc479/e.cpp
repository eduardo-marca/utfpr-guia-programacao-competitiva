#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<pair<int, int>>> adj(n + 1);  // (vizinho, número da aresta)
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }

    // Ordem de BFS a partir de 1: todo pai aparece antes dos filhos.
    vector<int> ordem = {1}, pai(n + 1, 0), aresta_pai(n + 1, 0);
    for (int k = 0; k < (int)ordem.size(); k++) {
        int v = ordem[k];
        for (auto [u, i] : adj[v]) {
            if (u == pai[v]) continue;
            pai[u] = v;
            aresta_pai[u] = i;
            ordem.push_back(u);
        }
    }

    // Tamanho das subárvores: dos filhos para os pais.
    vector<int> tam(n + 1, 1);
    for (int k = n - 1; k >= 1; k--) tam[pai[ordem[k]]] += tam[ordem[k]];

    // x[v] guarda primeiro só a marca "some isto em toda a subárvore de v".
    vector<long long> x(n + 1, 0);
    for (int v = 2; v <= n; v++) {
        int i = aresta_pai[v];
        if (2 * tam[v] > n) {
            x[v] += i;  // a parte maior é a subárvore de v
        } else {
            x[1] += i;  // soma na árvore toda...
            x[v] -= i;  // ...e desconta na subárvore de v
        }
    }

    // Desce as marcas: cada vértice acumula as dos ancestrais.
    for (int k = 1; k < n; k++) x[ordem[k]] += x[pai[ordem[k]]];
    for (int v = 1; v <= n; v++) cout << x[v] << " \n"[v == n];
}
