// Multiplicação de cadeias de matrizes: a matriz i tem dimensões
// d[i] x d[i+1] (0 <= i < n). Menor número de multiplicações escalares e
// a parentização ótima. dp[i][j] = custo ótimo para o produto i..j.
// O(n^3).
pair<ll, string> cadeia_matrizes(const vll& d) {
    int n = sz(d) - 1;
    vector<vll> dp(n, vll(n, 0));
    vector<vi> corte(n, vi(n, -1));
    for (int len = 2; len <= n; len++)              // intervalos menores antes
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;
            for (int k = i; k < j; k++) {           // último produto: (i..k)(k+1..j)
                ll c = dp[i][k] + dp[k + 1][j]
                     + d[i] * d[k + 1] * d[j + 1];
                if (c < dp[i][j]) dp[i][j] = c, corte[i][j] = k;
            }
        }
    function<string(int, int)> monta = [&](int i, int j) -> string {
        if (i == j) return "M" + to_string(i);
        int k = corte[i][j];
        return "(" + monta(i, k) + " " + monta(k + 1, j) + ")";
    };
    return {dp[0][n - 1], monta(0, n - 1)};
}
