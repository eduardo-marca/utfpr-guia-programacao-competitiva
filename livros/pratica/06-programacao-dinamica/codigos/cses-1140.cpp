// CSES 1140 (Projects): maior soma de recompensas escolhendo projetos
// [a, b] sem nenhum dia em comum. Ordena pelo fim e, para cada projeto,
// acha com busca binária quantos terminam antes do seu início.
// O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<array<ll, 3>> p(n);          // {fim, início, recompensa}
    for (auto& [b, a, r] : p) cin >> a >> b >> r;
    sort(all(p));
    vll fim(n);
    for (int i = 0; i < n; i++) fim[i] = p[i][0];
    // dp[i]: melhor soma usando só os i primeiros projetos (pelo fim)
    vll dp(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        auto [b, a, r] = p[i - 1];
        // os j primeiros projetos terminam antes do dia a
        int j = lower_bound(all(fim), a) - fim.begin();
        dp[i] = max(dp[i - 1], dp[j] + r);   // sem ou com o projeto i
    }
    cout << dp[n] << '\n';
}
