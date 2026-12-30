// Maior subsequência comum (LCS) de s e t, com reconstrução. O(n m).
// dp[i][j] = LCS dos prefixos s[0..i) e t[0..j).
string lcs(const string& s, const string& t) {
    int n = sz(s), m = sz(t);
    vector<vi> dp(n + 1, vi(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = s[i - 1] == t[j - 1] ? dp[i - 1][j - 1] + 1
                                            : max(dp[i - 1][j], dp[i][j - 1]);
    string r;                       // refaz as escolhas a partir do fim
    for (int i = n, j = m; i > 0 && j > 0;) {
        if (s[i - 1] == t[j - 1]) r += s[i - 1], i--, j--;
        else if (dp[i - 1][j] >= dp[i][j - 1]) i--;
        else j--;
    }
    reverse(all(r));
    return r;
}
