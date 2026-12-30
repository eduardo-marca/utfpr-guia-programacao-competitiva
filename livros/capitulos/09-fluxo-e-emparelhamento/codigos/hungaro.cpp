// Algoritmo húngaro (problema da designação). a[i][j]: custo de dar a
// tarefa j ao trabalhador i, com n trabalhadores <= m tarefas. Devolve
// {custo mínimo, tarefa de cada trabalhador}. O(n^2 m).
// Para maximizar, use -a[i][j]. Adaptado do KACTL (domínio público, CC0).
pair<ll, vi> hungaro(const vector<vll>& a) {
    if (a.empty()) return {0, {}};
    int n = sz(a) + 1, m = sz(a[0]) + 1;  // índices 1..; coluna 0 é fictícia
    vll u(n, 0), v(m, 0);                 // potenciais de linhas e colunas
    vi p(m, 0), resp(n - 1);              // p[j]: linha na coluna j (0 = livre)
    for (int i = 1; i < n; i++) {
        p[0] = i;                         // a linha i começa na coluna 0
        int j0 = 0;
        vll dist(m, LLONG_MAX);
        vi pre(m, -1);
        vector<bool> feito(m, false);
        do {                              // Dijkstra nos custos reduzidos
            feito[j0] = true;
            int i0 = p[j0], j1 = 0;
            ll delta = LLONG_MAX;
            for (int j = 1; j < m; j++)
                if (!feito[j]) {
                    ll cur = a[i0 - 1][j - 1] - u[i0] - v[j];
                    if (cur < dist[j]) dist[j] = cur, pre[j] = j0;
                    if (dist[j] < delta) delta = dist[j], j1 = j;
                }
            for (int j = 0; j < m; j++)   // ajusta potenciais
                if (feito[j]) u[p[j]] += delta, v[j] -= delta;
                else dist[j] -= delta;
            j0 = j1;
        } while (p[j0] != 0);             // até achar uma coluna livre
        while (j0) {                      // inverte o caminho alternante
            int j1 = pre[j0];
            p[j0] = p[j1], j0 = j1;
        }
    }
    for (int j = 1; j < m; j++)
        if (p[j]) resp[p[j] - 1] = j - 1;
    return {-v[0], resp};
}
