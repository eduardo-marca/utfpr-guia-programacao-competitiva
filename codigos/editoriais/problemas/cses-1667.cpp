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

    vector<int> pai(n + 1, 0);  // de onde a busca chegou; 0 = não visitado
    queue<int> fila;
    // Começa em n, para que os pais já apontem o caminho de 1 até n.
    pai[n] = n;
    fila.push(n);
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int v : adj[u]) {
            if (pai[v] != 0) continue;
            pai[v] = u;
            fila.push(v);
        }
    }

    if (pai[1] == 0) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vector<int> rota = {1};
    while (rota.back() != n) rota.push_back(pai[rota.back()]);
    cout << rota.size() << '\n';
    for (int v : rota) cout << v << ' ';
    cout << '\n';
}
