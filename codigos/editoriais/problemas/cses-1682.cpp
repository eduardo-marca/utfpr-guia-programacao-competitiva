#include <bits/stdc++.h>
using namespace std;

// Marca as cidades alcançadas a partir da cidade 1.
vector<bool> alcanca(const vector<vector<int>>& adj) {
    vector<bool> visto(adj.size(), false);
    queue<int> fila;
    visto[1] = true;
    fila.push(1);
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int v : adj[u])
            if (!visto[v]) {
                visto[v] = true;
                fila.push(v);
            }
    }
    return visto;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1), inv(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        inv[b].push_back(a);  // o mesmo voo, ao contrário
    }

    vector<bool> ida = alcanca(adj);    // 1 chega a v?
    vector<bool> volta = alcanca(inv);  // v chega a 1?
    for (int v = 1; v <= n; v++) {
        if (!ida[v]) {
            cout << "NO\n" << 1 << ' ' << v << '\n';
            return 0;
        }
        if (!volta[v]) {
            cout << "NO\n" << v << ' ' << 1 << '\n';
            return 0;
        }
    }
    cout << "YES\n";
}
