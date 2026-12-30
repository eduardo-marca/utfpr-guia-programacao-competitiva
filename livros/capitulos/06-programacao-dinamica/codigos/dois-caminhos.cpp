// Dois caminhos ao mesmo tempo numa grade n x n: os dois vão de (0, 0)
// a (n-1, n-1), só para baixo ou para a direita. Maior soma das células
// visitadas, contando uma vez a célula comum. O(n^3) tempo, O(n^2)
// memória. Equivale a ir, voltar e somar as células distintas.
ll dois_caminhos(const vector<vll>& g) {
    const ll RUIM = -4e18;
    int n = sz(g);
    // dp[i][j]: na diagonal d, o 1º está em (i, d-i) e o 2º em (j, d-j),
    // com i <= j (basta: trocar os dois não muda a soma)
    vector<vll> dp(n, vll(n, RUIM));
    dp[0][0] = g[0][0];
    for (int d = 1; d <= 2 * n - 2; d++) {
        vector<vll> nv(n, vll(n, RUIM));
        for (int i = max(0, d - n + 1); i <= min(d, n - 1); i++)
            for (int j = i; j <= min(d, n - 1); j++) {
                ll m = dp[i][j];                   // os dois para a direita
                if (i) m = max(m, dp[i - 1][j]);   // só o 1º desceu
                if (j > i) m = max(m, dp[i][j - 1]);     // só o 2º desceu
                if (i && j) m = max(m, dp[i - 1][j - 1]);  // os dois
                if (m == RUIM) continue;
                nv[i][j] = m + g[i][d - i] + (i != j ? g[j][d - j] : 0);
            }
        swap(dp, nv);
    }
    return dp[n - 1][n - 1];
}
