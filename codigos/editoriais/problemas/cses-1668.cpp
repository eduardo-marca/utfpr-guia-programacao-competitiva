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

    vector<int> time(n + 1, 0);  // 0 = ainda sem time
    for (int s = 1; s <= n; s++) {
        if (time[s] != 0) continue;
        time[s] = 1;  // grupo novo: o primeiro aluno vai para o time 1
        queue<int> fila;
        fila.push(s);
        while (!fila.empty()) {
            int u = fila.front();
            fila.pop();
            for (int v : adj[u]) {
                if (time[v] == 0) {
                    time[v] = 3 - time[u];  // o outro time
                    fila.push(v);
                } else if (time[v] == time[u]) {
                    cout << "IMPOSSIBLE\n";
                    return 0;
                }
            }
        }
    }
    for (int i = 1; i <= n; i++) cout << time[i] << ' ';
    cout << '\n';
}
