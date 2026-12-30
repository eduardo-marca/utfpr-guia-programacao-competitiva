// Problema do carteiro chinês: passeio FECHADO de menor custo que usa
// cada aresta pelo menos uma vez. Arestas {u, v, peso >= 0}. As duas
// funções devolvem o custo, ou -1 se não há. O passeio em si é o
// circuito euleriano do grafo com as arestas repetidas. Requer mcmf.cpp.
#include "mcmf.cpp"
using Arestas = vector<tuple<int, int, ll>>;

// (1) Grafo DIRIGIDO: fluxo de custo mínimo com até m unidades.
ll carteiro_dirigido(int n, const Arestas& ar) {
    if (ar.empty()) return 0;
    vi sobra(n, 0);                       // chegadas - saídas
    vector<vi> ida(n), volta(n);
    MCMF f(n + 2);
    ll custo = 0, falta = 0;
    for (auto [u, v, w] : ar) {
        custo += w, sobra[v]++, sobra[u]--;
        ida[u].push_back(v), volta[v].push_back(u);
        f.add(u, v, sz(ar), w);           // repetir u -> v
    }
    // tudo que tem aresta precisa alcançar e ser alcançado
    for (auto& g : {ida, volta}) {
        vector<bool> vis(n, false);
        vi fila = {get<0>(ar[0])};
        vis[fila[0]] = true;
        for (int i = 0; i < sz(fila); i++)
            for (int v : g[fila[i]])
                if (!vis[v]) vis[v] = true, fila.push_back(v);
        for (auto [u, v, w] : ar) if (!vis[u] || !vis[v]) return -1;
    }
    for (int v = 0; v < n; v++) {
        if (sobra[v] > 0) f.add(n, v, sobra[v], 0), falta += sobra[v];
        if (sobra[v] < 0) f.add(v, n + 1, -sobra[v], 0);
    }
    return custo + f.fluxo(n, n + 1, falta).second;
}

// (2) Grafo NÃO dirigido, com k vértices de grau ímpar (k <= 20).
//     O(n^3 + 2^k k): Floyd-Warshall e emparelhamento dos ímpares.
ll carteiro(int n, const Arestas& ar) {
    if (ar.empty()) return 0;
    const ll INF = LLONG_MAX / 4;
    vector<vll> d(n, vll(n, INF));
    vi grau(n, 0), imp;
    ll custo = 0;
    for (int v = 0; v < n; v++) d[v][v] = 0;
    for (auto [u, v, w] : ar) {
        custo += w, grau[u]++, grau[v]++;
        d[u][v] = min(d[u][v], w), d[v][u] = min(d[v][u], w);
    }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    for (int v = 0; v < n; v++) {
        if (grau[v] && d[get<0>(ar[0])][v] >= INF) return -1;   // desconexo
        if (grau[v] % 2) imp.push_back(v);
    }
    int k = sz(imp);
    vll dp(1 << k, INF);                  // dp[m]: ímpares de m emparelhados
    dp[0] = 0;
    for (int m = 0; m + 1 < (1 << k); m++) {
        if (dp[m] >= INF) continue;
        int i = __builtin_ctz(~m);        // o menor ímpar ainda sem par
        for (int j = i + 1; j < k; j++)
            if (!(m >> j & 1)) {
                ll& r = dp[m | 1 << i | 1 << j];
                r = min(r, dp[m] + d[imp[i]][imp[j]]);
            }
    }
    return custo + dp.back();
}
