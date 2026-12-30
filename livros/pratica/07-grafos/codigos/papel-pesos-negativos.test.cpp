// Confere o exercício de papel "papel-pesos-negativos". Grafo:
// 0->1 (2), 0->2 (3), 2->1 (-2), 1->3 (2).
// Cole aqui o Dijkstra da apostila (dijkstra.cpp):
#include "capitulos/07-grafos/codigos/dijkstra.cpp"

int main() {
    vector<tuple<int, int, ll>> e = {{0, 1, 2}, {0, 2, 3}, {2, 1, -2}, {1, 3, 2}};
    int n = 4;
    auto monta = [&](ll soma) {
        vector<vector<pair<int, ll>>> adj(n);
        for (auto [a, b, w] : e) adj[a].push_back({b, w + soma});
        return adj;
    };
    // (a) versão que fecha o vértice na primeira saída da fila e não
    //     relaxa vértices fechados
    {
        auto adj = monta(0);
        vll d(n, INF);
        vector<bool> fechado(n, false);
        priority_queue<pll, vector<pll>, greater<pll>> pq;
        d[0] = 0, pq.push({0, 0});
        vi ordem;
        while (!pq.empty()) {
            auto [du, u] = pq.top();
            pq.pop();
            if (fechado[u]) continue;
            fechado[u] = true, ordem.push_back(u);
            for (auto [v, w] : adj[u])
                if (!fechado[v] && d[u] + w < d[v]) d[v] = d[u] + w, pq.push({d[v], v});
        }
        assert((ordem == vi{0, 1, 2, 3}));
        assert((d == vll{0, 2, 3, 4}));
    }
    // (b) a versão da apostila acerta, reprocessando o vértice 1
    {
        auto [d, pai] = dijkstra(monta(0), 0);
        assert((d == vll{0, 1, 3, 3}));
    }
    // (c) somar 2 em todos os pesos: o caminho direto 0->1 (4) ganha do
    //     caminho 0->2->1 (5 + 0 = 5), que era o melhor
    {
        auto [d, pai] = dijkstra(monta(2), 0);
        assert(d[1] == 4 && pai[1] == 0);
        assert(3 + 2 + (-2 + 2) == 5);
    }
}
