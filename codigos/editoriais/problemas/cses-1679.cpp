#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);  // adj[a]: cursos que dependem de a
    vector<int> faltam(n + 1, 0);    // requisitos ainda não cumpridos
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        faltam[b]++;
    }

    queue<int> liberados;
    for (int i = 1; i <= n; i++)
        if (faltam[i] == 0) liberados.push(i);

    vector<int> ordem;
    while (!liberados.empty()) {
        int u = liberados.front();
        liberados.pop();
        ordem.push_back(u);
        for (int v : adj[u])
            if (--faltam[v] == 0) liberados.push(v);
    }

    if ((int)ordem.size() < n) {
        cout << "IMPOSSIBLE\n";  // sobrou um ciclo
        return 0;
    }
    for (int u : ordem) cout << u << ' ';
    cout << '\n';
}
