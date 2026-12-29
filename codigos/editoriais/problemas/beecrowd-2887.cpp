#include <bits/stdc++.h>
using namespace std;

const int LOG = 17;  // 2^17 > 10^5

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // sobe[k][v]: ancestral de v que está 2^k níveis acima
    vector<vector<int>> sobe(LOG, vector<int>(n + 1, 1));
    vector<int> prof(n + 1, 0), ordem = {1};
    for (int i = 0; i < (int)ordem.size(); i++) {  // BFS desde a raiz 1
        int u = ordem[i];
        for (int v : adj[u])
            if (v != sobe[0][u]) {
                sobe[0][v] = u;
                prof[v] = prof[u] + 1;
                ordem.push_back(v);
            }
    }
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= n; v++)
            sobe[k][v] = sobe[k - 1][sobe[k - 1][v]];

    auto lca = [&](int a, int b) {
        if (prof[a] < prof[b]) swap(a, b);
        for (int k = LOG - 1; k >= 0; k--)
            if (prof[a] - prof[b] >= 1 << k) a = sobe[k][a];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (sobe[k][a] != sobe[k][b]) {
                a = sobe[k][a];
                b = sobe[k][b];
            }
        return sobe[0][a];
    };
    auto dist = [&](int a, int b) {
        return prof[a] + prof[b] - 2 * prof[lca(a, b)];
    };

    while (q--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        int linhas = dist(a, b) + dist(c, d);
        int trocas = min(dist(a, c) + dist(b, d), dist(a, d) + dist(b, c));
        // Negativo só quando as linhas não se encontram
        int comum = linhas - trocas;
        cout << (comum < 0 ? 0 : comum / 2 + 1) << '\n';
    }
}
