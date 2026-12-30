// Otimização de Knuth para DPs de intervalo da forma
//   dp[i][j] = min_{i <= k < j} dp[i][k] + dp[k+1][j] + C(i, j).
// Se C satisfaz a desigualdade do quadrângulo e é monótona em intervalos,
// opt[i][j-1] <= opt[i][j] <= opt[i+1][j], e o total cai de O(n^3)
// para O(n^2). Exemplo: juntar n pilhas vizinhas, duas a duas, pagando
// o tamanho da pilha resultante; devolve o custo mínimo.
ll juntar_pilhas(const vll& a) {
    int n = sz(a);
    if (n == 0) return 0;
    vll p(n + 1, 0);
    for (int i = 0; i < n; i++) p[i + 1] = p[i] + a[i];
    vector<vll> dp(n, vll(n, 0));
    vector<vi> opt(n, vi(n));
    for (int i = 0; i < n; i++) opt[i][i] = i;
    for (int len = 2; len <= n; len++)
        for (int i = 0, j = len - 1; j < n; i++, j++) {
            dp[i][j] = LLONG_MAX;
            for (int k = opt[i][j - 1]; k <= min(j - 1, opt[i + 1][j]); k++) {
                ll v = dp[i][k] + dp[k + 1][j] + p[j + 1] - p[i];
                if (v < dp[i][j]) dp[i][j] = v, opt[i][j] = k;
            }
        }
    return dp[0][n - 1];
}
