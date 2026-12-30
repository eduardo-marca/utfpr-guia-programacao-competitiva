// DP com máscaras de bits. n <= ~20.

// (1) Caixeiro-viajante: menor ciclo que passa por todos os vértices uma
//     vez, começando e terminando em 0. w[i][j] = custo de i a j.
//     dp[S][v] = menor custo de um caminho que sai de 0, visita
//     exatamente S e termina em v. O(2^n n^2). Devolve {custo, ciclo}.
pair<ll, vi> tsp(const vector<vll>& w) {
    int n = sz(w);
    const ll INF = LLONG_MAX / 4;
    vector<vll> dp(1 << n, vll(n, INF));
    vector<vi> ant(1 << n, vi(n, -1));
    dp[1][0] = 0;
    for (int S = 1; S < (1 << n); S++)
        for (int v = 0; v < n; v++) {
            if (!(S >> v & 1) || dp[S][v] >= INF) continue;
            for (int u = 0; u < n; u++)
                if (!(S >> u & 1) && dp[S][v] + w[v][u] < dp[S | 1 << u][u]) {
                    dp[S | 1 << u][u] = dp[S][v] + w[v][u];
                    ant[S | 1 << u][u] = v;
                }
        }
    int cheio = (1 << n) - 1, fim = 0;
    ll best = n == 1 ? 0 : INF;
    for (int v = 1; v < n; v++)
        if (dp[cheio][v] < INF && dp[cheio][v] + w[v][0] < best)
            best = dp[cheio][v] + w[v][0], fim = v;
    vi ciclo;
    for (int S = cheio, v = fim; v != -1;) {        // refaz de trás para frente
        ciclo.push_back(v);
        int p = ant[S][v];
        S ^= 1 << v, v = p;
    }
    reverse(all(ciclo));
    return {best, ciclo};
}

// (2) Designação: n pessoas e n tarefas, c[i][j] = custo da pessoa i
//     fazer a tarefa j. A pessoa i escolhe entre as tarefas ainda livres;
//     a máscara diz quais tarefas já foram usadas (e, pelo número de bits,
//     qual é a próxima pessoa). O(2^n n).
ll designacao(const vector<vll>& c) {
    int n = sz(c);
    vll dp(1 << n, LLONG_MAX);
    dp[0] = 0;
    for (int S = 0; S < (1 << n); S++) {
        if (dp[S] == LLONG_MAX) continue;
        int i = __builtin_popcount(S);              // próxima pessoa
        if (i == n) continue;
        for (int j = 0; j < n; j++)
            if (!(S >> j & 1))
                dp[S | 1 << j] = min(dp[S | 1 << j], dp[S] + c[i][j]);
    }
    return dp[(1 << n) - 1];
}
