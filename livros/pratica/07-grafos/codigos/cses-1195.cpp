// CSES 1195 (Flight Discount): rota mais barata de 1 a n podendo pagar
// metade (arredondada para baixo) de UM voo. Dijkstra no grafo de
// estados (cidade, cupom já usado?): vértice v = cupom ainda guardado,
// v + n = cupom já usado.
// O((n + m) log n).
// Cole aqui o Dijkstra da apostila (dijkstra.cpp):
#include "capitulos/07-grafos/codigos/dijkstra.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, ll>>> adj(2 * n);
    for (int i = 0; i < m; i++) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        a--, b--;
        adj[a].push_back({b, c});            // sem usar o cupom
        adj[a + n].push_back({b + n, c});    // cupom já usado antes
        adj[a].push_back({b + n, c / 2});    // usa o cupom neste voo
    }
    auto [dist, pai] = dijkstra(adj, 0);
    cout << dist[2 * n - 1] << '\n';         // em n, com o cupom já usado
}
