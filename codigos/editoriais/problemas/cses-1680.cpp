#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    vector<int> chegam(n + 1, 0);  // voos que chegam e ainda não foram usados
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        chegam[b]++;
    }

    // maior[v]: mais cidades em uma rota de 1 até v; 0 = v não é alcançada
    vector<int> maior(n + 1, 0), pai(n + 1, 0);
    maior[1] = 1;
    queue<int> fila;
    for (int v = 1; v <= n; v++)
        if (chegam[v] == 0) fila.push(v);
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int v : adj[u]) {
            if (maior[u] > 0 && maior[u] + 1 > maior[v]) {
                maior[v] = maior[u] + 1;
                pai[v] = u;
            }
            if (--chegam[v] == 0) fila.push(v);  // maior[v] está pronto
        }
    }

    if (maior[n] == 0) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vector<int> rota;
    for (int v = n; v != 0; v = pai[v]) rota.push_back(v);
    reverse(rota.begin(), rota.end());
    cout << rota.size() << '\n';
    for (int v : rota) cout << v << ' ';
    cout << '\n';
}
