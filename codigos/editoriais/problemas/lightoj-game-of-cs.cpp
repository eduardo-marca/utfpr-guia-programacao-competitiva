#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int, int>>> adj;  // (vizinho, peso)

// Valor de Grundy do que está pendurado em v.
int grundy(int v, int pai) {
    int x = 0;
    for (auto [u, w] : adj[v]) {
        if (u == pai) continue;
        int g = grundy(u, v);
        if (w == 1) x ^= g + 1;            // pintar corta o ramo
        else if (w % 2 == 0) x ^= g;       // as pinturas se cancelam
        else x ^= g ^ 1;                   // sobra uma pintura avulsa
    }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    for (int caso = 1; caso <= t; caso++) {
        int n;
        cin >> n;
        adj.assign(n, {});
        for (int i = 0; i < n - 1; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        cout << "Case " << caso << ": "
             << (grundy(0, -1) != 0 ? "Emily" : "Jolly") << '\n';
    }
}
