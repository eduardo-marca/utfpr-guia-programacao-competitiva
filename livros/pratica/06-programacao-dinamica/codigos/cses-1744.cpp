// CSES 1744 (Rectangle Cutting): menor número de cortes retos para
// dividir um retângulo a x b em quadrados. Basta tentar cortes até a
// metade (os outros são simétricos). O(a b (a + b)), memória O(a b).
int main() {
    int a, b;
    cin >> a >> b;
    // dp[i][j]: menor número de cortes para o retângulo i x j
    vector<vi> dp(a + 1, vi(b + 1, INT_MAX));
    for (int i = 1; i <= a; i++)
        for (int j = 1; j <= b; j++) {
            if (i == j) {
                dp[i][j] = 0;           // já é um quadrado
                continue;
            }
            for (int k = 1; k <= i / 2; k++)    // corte horizontal
                dp[i][j] = min(dp[i][j], dp[k][j] + dp[i - k][j] + 1);
            for (int k = 1; k <= j / 2; k++)    // corte vertical
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[i][j - k] + 1);
        }
    cout << dp[a][b] << '\n';
}
