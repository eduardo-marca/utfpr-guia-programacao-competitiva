// Otimização por divisão e conquista. Calcula uma camada da DP
//   novo[i] = min_{j < i} ant[j] + C(j, i),   para i em [l, r],
// supondo opt(i) <= opt(i+1) (vale se C satisfaz a desigualdade do
// quadrângulo). O(n log n) avaliações de C por camada.
// Exemplo: dividir a[0..n-1] em k blocos contíguos não vazios
// minimizando a soma dos quadrados das somas dos blocos: O(k n log n).
const ll INF = LLONG_MAX / 4;
template <class F>
void camada(const vll& ant, vll& novo, int l, int r, int optl, int optr,
            F C) {
    if (l > r) return;
    int m = (l + r) / 2, opt = optl;
    novo[m] = INF;
    for (int j = optl; j <= min(m - 1, optr); j++) {
        if (ant[j] >= INF) continue;
        ll v = ant[j] + C(j, m);
        if (v < novo[m]) novo[m] = v, opt = j;
    }
    camada(ant, novo, l, m - 1, optl, opt, C);   // opt à esquerda <= opt
    camada(ant, novo, m + 1, r, opt, optr, C);   // opt à direita >= opt
}
ll particao_quadrados(const vll& a, int k) {     // 1 <= k <= n
    int n = sz(a);
    vll p(n + 1, 0);
    for (int i = 0; i < n; i++) p[i + 1] = p[i] + a[i];
    auto C = [&](int j, int i) { return (p[i] - p[j]) * (p[i] - p[j]); };
    vll dp(n + 1, INF);                          // dp[i]: prefixo a[0..i-1]
    dp[0] = 0;
    for (int c = 1; c <= k; c++) {
        vll nd(n + 1, INF);
        camada(dp, nd, 1, n, 0, n - 1, C);
        dp = nd;
    }
    return dp[n];
}
