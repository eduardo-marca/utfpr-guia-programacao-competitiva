// CSES 1637 (Removing Digits): menor número de passos para levar n a 0,
// subtraindo em cada passo um dos dígitos do número atual.
// O(n log n) (cada número tem até 7 dígitos), memória O(n).
int main() {
    int n;
    cin >> n;
    // dp[x]: menor número de passos de x até 0
    vi dp(n + 1, INT_MAX);
    dp[0] = 0;
    for (int x = 1; x <= n; x++)
        for (int y = x; y > 0; y /= 10) {
            int d = y % 10;             // cada dígito de x
            if (d > 0) dp[x] = min(dp[x], dp[x - d] + 1);
        }
    cout << dp[n] << '\n';
}
