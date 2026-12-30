#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        // BFS a partir do vértice 1, guardando o nível e o pai de cada um.
        vector<int> nivel(n + 1, -1), pai(n + 1, 0);
        queue<int> fila;
        nivel[1] = 0;
        fila.push(1);
        int x = 0, y = 0;  // aresta entre dois vértices do mesmo nível
        while (!fila.empty()) {
            int v = fila.front();
            fila.pop();
            for (int u : adj[v]) {
                if (nivel[u] == -1) {
                    nivel[u] = nivel[v] + 1;
                    pai[u] = v;
                    fila.push(u);
                } else if (nivel[u] == nivel[v]) {
                    x = v, y = u;
                }
            }
        }
        if (x == 0) {
            cout << "-1\n";
            continue;
        }

        // Sobe de x e de y, no mesmo ritmo, até o primeiro ancestral comum.
        vector<int> ciclo, volta;
        while (x != y) {
            ciclo.push_back(x);
            volta.push_back(y);
            x = pai[x];
            y = pai[y];
        }
        ciclo.push_back(x);  // o ancestral comum entra uma vez só
        ciclo.insert(ciclo.end(), volta.rbegin(), volta.rend());

        cout << ciclo.size() << '\n';
        for (size_t i = 0; i < ciclo.size(); i++)
            cout << ciclo[i] << (i + 1 < ciclo.size() ? ' ' : '\n');
    }
}
