// Fluxo máximo simples para os testes deste capítulo (Ford-Fulkerson
// com DFS sobre uma matriz de capacidades). Só para grafos pequenos.
inline ll fluxo_bruto(vector<vll> cap, int s, int t) {
    int n = sz(cap);
    ll total = 0;
    while (true) {
        vi pai(n, -1);
        pai[s] = s;
        vi pilha = {s};
        while (!pilha.empty()) {
            int u = pilha.back();
            pilha.pop_back();
            for (int v = 0; v < n; v++)
                if (pai[v] == -1 && cap[u][v] > 0) pai[v] = u, pilha.push_back(v);
        }
        if (pai[t] == -1) return total;
        ll f = LLONG_MAX;
        for (int v = t; v != s; v = pai[v]) f = min(f, cap[pai[v]][v]);
        for (int v = t; v != s; v = pai[v]) cap[pai[v]][v] -= f, cap[v][pai[v]] += f;
        total += f;
    }
}
