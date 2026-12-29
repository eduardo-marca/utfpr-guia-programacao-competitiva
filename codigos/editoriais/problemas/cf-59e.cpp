#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> adj(n + 1);
    while (m--) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    vector<array<int, 3>> proibidas(k);
    for (auto& [a, b, c] : proibidas) cin >> a >> b >> c;
    sort(proibidas.begin(), proibidas.end());

    // Estado (u, v): estou em v e vim de u. O início é (0, 1).
    // antes[u][v]: cidade visitada antes de u, ou -1 se não visitado
    vector<vector<int>> antes(n + 1, vector<int>(n + 1, -1));
    queue<pair<int, int>> fila;
    antes[0][1] = 0;
    fila.push({0, 1});
    while (!fila.empty()) {
        auto [u, v] = fila.front();
        fila.pop();
        if (v == n) {  // primeira chegada: caminho mínimo
            vector<int> caminho;
            while (v != 0) {
                caminho.push_back(v);
                int t = antes[u][v];
                v = u;
                u = t;
            }
            reverse(caminho.begin(), caminho.end());
            cout << caminho.size() - 1 << '\n';
            for (int c : caminho) cout << c << ' ';
            cout << '\n';
            return 0;
        }
        for (int w : adj[v]) {
            if (antes[v][w] != -1) continue;  // teste barato primeiro
            array<int, 3> trio = {u, v, w};
            if (binary_search(proibidas.begin(), proibidas.end(), trio))
                continue;
            antes[v][w] = u;
            fila.push({v, w});
        }
    }
    cout << -1 << '\n';
}
