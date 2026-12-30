// Final 2023 J (Journey of the Robber): das cidades mais ricas para as mais
// pobres, a árvore de centroides guarda a mais próxima já inserida, com
// empate pelo menor número. O(N log N).
// Cole aqui a árvore de centroides do capítulo de árvores
#include "capitulos/08-arvores/codigos/centroide.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vi> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v), adj[v].push_back(u);
    }
    Centroide c(adj);
    const int INF = 1e9;
    // perto[a]: (distância até o centroide a, cidade).
    vector<pii> perto(n, {INF, -1});
    vi resp(n);
    for (int v = n - 1; v >= 0; v--) {
        pii melhor = {INF, v};            // a mais rica fica onde está
        for (int a = v; a != -1; a = c.pc[a]) {
            auto [d, w] = perto[a];
            if (w != -1) melhor = min(melhor, {d + c.dist[v][c.nivel[a]], w});
        }
        resp[v] = melhor.second;
        for (int a = v; a != -1; a = c.pc[a])
            perto[a] = min(perto[a], {c.dist[v][c.nivel[a]], v});
    }
    for (int v = 0; v < n; v++) cout << resp[v] + 1 << " \n"[v == n - 1];
}
