#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<bool> visitada(n + 1, false);
    vector<int> representantes;  // uma cidade de cada componente
    for (int s = 1; s <= n; s++) {
        if (visitada[s]) continue;
        representantes.push_back(s);
        visitada[s] = true;
        queue<int> fila;
        fila.push(s);
        while (!fila.empty()) {
            int u = fila.front();
            fila.pop();
            for (int v : adj[u]) {
                if (visitada[v]) continue;
                visitada[v] = true;
                fila.push(v);
            }
        }
    }

    cout << representantes.size() - 1 << '\n';
    for (size_t i = 1; i < representantes.size(); i++)
        cout << representantes[i - 1] << ' ' << representantes[i] << '\n';
}
