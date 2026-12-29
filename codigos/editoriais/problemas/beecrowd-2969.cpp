#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, r;
    cin >> n >> r;
    map<int, vector<int>> porTemp;  // temperatura -> planetas com ela
    for (int i = 1; i <= n; i++) {
        int t;
        cin >> t;
        porTemp[t].push_back(i);
    }
    vector<vector<int>> grupos;  // do mais frio ao mais quente
    for (auto& [t, planetas] : porTemp) grupos.push_back(planetas);
    int g = grupos.size();

    vector<vector<int>> direta(n + 1, vector<int>(n + 1, INF));
    while (r--) {
        int x, y, d;
        cin >> x >> y >> d;
        direta[x][y] = direta[y][x] = d;
    }

    struct Pedido { int a, b, id; };
    int q;
    cin >> q;
    // pedidos[t][k]: os que permitem k temperaturas do lado t
    vector<vector<Pedido>> pedidos[2];
    pedidos[0].resize(g + 1);
    pedidos[1].resize(g + 1);
    for (int i = 0; i < q; i++) {
        int a, b, k, t;
        cin >> a >> b >> k >> t;
        pedidos[t][min(k, g)].push_back({a, b, i});
    }

    vector<int> resp(q);
    for (int t = 0; t < 2; t++) {
        if (t == 1) reverse(grupos.begin(), grupos.end());  // calor antes
        auto dist = direta;
        for (int k = 1; k <= g; k++) {
            for (int p : grupos[k - 1])  // libera os planetas do grupo
                for (int a = 1; a <= n; a++)
                    for (int b = 1; b <= n; b++)
                        dist[a][b] = min(dist[a][b], dist[a][p] + dist[p][b]);
            for (auto [a, b, id] : pedidos[t][k])
                resp[id] = dist[a][b] >= INF ? -1 : dist[a][b];
        }
    }
    for (int v : resp) cout << v << '\n';
}
