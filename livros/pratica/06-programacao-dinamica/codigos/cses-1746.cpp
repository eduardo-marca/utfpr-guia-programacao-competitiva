// CSES 1746 (Array Description): conta os vetores com valores em 1..m
// que respeitam as posições conhecidas (0 = livre) e em que vizinhos
// diferem de no máximo 1. Resposta módulo 1e9+7. O(n m), memória O(m).
const ll MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vi x(n);
    for (int& v : x) cin >> v;
    // dp[v]: formas de preencher até a posição i terminando com o valor v
    // (dp[0] e dp[m + 1] ficam 0 e evitam testar as bordas)
    vll dp(m + 2, 0);
    for (int v = 1; v <= m; v++) dp[v] = (x[0] == 0 || x[0] == v);
    for (int i = 1; i < n; i++) {
        vll novo(m + 2, 0);
        for (int v = 1; v <= m; v++)
            if (x[i] == 0 || x[i] == v)
                novo[v] = (dp[v - 1] + dp[v] + dp[v + 1]) % MOD;
        dp = novo;
    }
    ll total = 0;
    for (int v = 1; v <= m; v++) total = (total + dp[v]) % MOD;
    cout << total << '\n';
}
