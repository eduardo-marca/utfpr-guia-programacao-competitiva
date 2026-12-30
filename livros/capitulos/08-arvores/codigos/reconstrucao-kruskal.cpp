// Árvore de reconstrução de Kruskal. Folhas 0..n-1: vértices do grafo; cada
// união do Kruskal cria um nó com o peso da aresta, pai das duas partes.
//   gargalo(u, v): menor W tal que as arestas de peso <= W ligam u e v
//                  (u != v; LLONG_MAX se nem todas ligam)
//   componente(v, W): [l, r) tal que folhas[l..r) é a componente de v usando
//                  só arestas de peso <= W
// arestas = {peso, u, v}. O(m log m + n log n); consultas O(log n).
struct ReconstrucaoKruskal {
    int n, N;                       // N: nós criados até agora
    vi pai, tam, ini, folhas;
    vll peso;
    vector<vi> filhos, up;
    int acha(int x) {
        while (pai[x] != x) x = pai[x] = pai[pai[x]];
        return x;
    }
    ReconstrucaoKruskal(int n, vector<tuple<ll, int, int>> arestas)
        : n(n), N(n), pai(2 * n), tam(2 * n, 1), ini(2 * n), folhas(n),
          peso(2 * n, LLONG_MIN), filhos(2 * n), up(1, vi(2 * n)) {
        iota(all(pai), 0), iota(all(up[0]), 0);
        sort(all(arestas));
        for (auto [w, u, v] : arestas) {
            int a = acha(u), b = acha(v);
            if (a == b) continue;
            pai[a] = pai[b] = up[0][a] = up[0][b] = N;
            peso[N] = w, tam[N] = tam[a] + tam[b], filhos[N++] = {a, b};
        }
        int livre = 0;
        for (int x = N - 1; x >= 0; x--) {      // o pai tem índice maior
            if (up[0][x] == x) ini[x] = livre, livre += tam[x];     // raiz
            int p = ini[x];
            for (int f : filhos[x]) ini[f] = p, p += tam[f];
            if (x < n) folhas[ini[x]] = x;
        }
        for (int k = 1; (1 << k) < 2 * n; k++) {
            up.push_back(up[k - 1]);
            for (int x = 0; x < N; x++) up[k][x] = up[k - 1][up[k - 1][x]];
        }
    }
    bool contem(int x, int v) {     // a folha v está abaixo de x?
        return ini[x] <= ini[v] && ini[v] < ini[x] + tam[x];
    }
    ll gargalo(int u, int v) {
        for (int k = sz(up) - 1; k >= 0; k--)
            if (!contem(up[k][u], v)) u = up[k][u];
        u = up[0][u];
        return contem(u, v) ? peso[u] : LLONG_MAX;
    }
    pii componente(int v, ll W) {
        for (int k = sz(up) - 1; k >= 0; k--)
            if (peso[up[k][v]] <= W) v = up[k][v];
        return {ini[v], ini[v] + tam[v]};
    }
};
