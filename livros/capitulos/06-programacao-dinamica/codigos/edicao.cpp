// Distância de edição (Levenshtein): menor número de inserções, remoções
// e substituições de caracteres que transformam s em t. O(n m).
// dp[i][j] = distância entre os prefixos s[0..i) e t[0..j).
int edicao(const string& s, const string& t) {
    int n = sz(s), m = sz(t);
    vector<vi> dp(n + 1, vi(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = i;   // remove tudo
    for (int j = 0; j <= m; j++) dp[0][j] = j;   // insere tudo
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = min({dp[i - 1][j] + 1,                        // remove
                            dp[i][j - 1] + 1,                        // insere
                            dp[i - 1][j - 1] + (s[i - 1] != t[j - 1])}); // troca
    return dp[n][m];
}
