// CSES 1669 (Round Trip): um ciclo simples com pelo menos 3 cidades num
// grafo não dirigido (sem arestas repetidas), ou IMPOSSIBLE. DFS: a
// primeira aresta para um vértice já visitado que não é o pai fecha um
// ciclo com o caminho da árvore. O(n + m), iterativa.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vi> adj(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    vi pai(n, -2), prox(n, 0);       // pai == -2: não visitado
    vi ciclo;
    for (int s = 0; s < n && ciclo.empty(); s++) {
        if (pai[s] != -2) continue;
        pai[s] = -1;
        vi st = {s};                 // pilha = caminho da raiz até o topo
        while (!st.empty() && ciclo.empty()) {
            int u = st.back();
            if (prox[u] == sz(adj[u])) { st.pop_back(); continue; }
            int v = adj[u][prox[u]++];
            if (v == pai[u]) continue;
            if (pai[v] == -2) {      // aresta da árvore
                pai[v] = u, st.push_back(v);
            } else {                 // v é ancestral de u: fecha o ciclo
                for (int x = u; x != v; x = pai[x]) ciclo.push_back(x);
                ciclo.push_back(v), ciclo.push_back(u);
            }
        }
    }
    if (ciclo.empty()) {
        cout << "IMPOSSIBLE\n";
    } else {
        cout << sz(ciclo) << '\n';
        for (int i = 0; i < sz(ciclo); i++)
            cout << ciclo[i] + 1 << " \n"[i == sz(ciclo) - 1];
    }
}
