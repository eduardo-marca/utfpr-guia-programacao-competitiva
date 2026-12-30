#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using vi = vector<int>;

// SBC 2023 D (Desvio): para cada rua, o menor caminho entre as pontas
// sem usá-la. De cada origem, um Dijkstra denso guarda as duas menores
// distâncias com PRIMEIRA rua diferente. O(n^3).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int INF = 1e9;
    int n, m;
    cin >> n >> m;
    vector<vi> peso(n, vi(n, INF)), desvio(n, vi(n, INF));
    vector<pii> ruas(m);
    for (auto& [u, v] : ruas) {
        int l;
        cin >> u >> v >> l;
        u--, v--;
        peso[u][v] = peso[v][u] = l;
    }
    struct Rotulo { int d = 1000000000, prim = -1; bool pronto = false; };
    for (int s = 0; s < n; s++) {
        vector<array<Rotulo, 2>> r(n);   // r[v][0].d <= r[v][1].d
        auto oferece = [&](int v, int d, int prim) {
            auto& [a, b] = r[v];
            if (v == s) return;
            if (prim == a.prim) {
                if (d < a.d) a.d = d;
            } else if (d < a.d) {
                b = a, a = {d, prim, false};
            } else if (d < b.d) {
                b = {d, prim, false};
            }
        };
        for (int v = 0; v < n; v++)
            if (peso[s][v] < INF) oferece(v, peso[s][v], v);
        while (true) {
            int u = -1, k = 0;
            for (int v = 0; v < n; v++)
                for (int j = 0; j < 2; j++)
                    if (!r[v][j].pronto && r[v][j].d < INF
                        && (u == -1 || r[v][j].d < r[u][k].d)) u = v, k = j;
            if (u == -1) break;
            r[u][k].pronto = true;
            auto [d, prim, ok] = r[u][k];
            for (int v = 0; v < n; v++)
                if (peso[u][v] < INF) oferece(v, d + peso[u][v], prim);
        }
        for (int v = 0; v < n; v++)      // o melhor que não começa em s-v
            desvio[s][v] = r[v][r[v][0].prim == v].d;
    }
    for (auto [u, v] : ruas)
        cout << (desvio[u][v] < INF ? desvio[u][v] : -1) << '\n';
}
