// Binomiais sem módulo primo.

// (1) Triângulo de Pascal: C[n][k] para 0 <= k <= n <= N, módulo m
//     qualquer (m não precisa ser primo). O(N^2).
vector<vll> pascal(int N, ll m) {
    vector<vll> C(N + 1, vll(N + 1, 0));
    for (int n = 0; n <= N; n++) {
        C[n][0] = 1 % m;
        for (int k = 1; k <= n; k++) C[n][k] = (C[n - 1][k - 1] + C[n - 1][k]) % m;
    }
    return C;
}

// (2) Valor exato de C(n, k), enquanto o resultado couber em long long.
//     Após o passo i, r = C(n - k + i, i), que é inteiro; o produto
//     intermediário usa __int128 para não estourar. O(k).
ll binom_exato(ll n, ll k) {
    if (k < 0 || k > n) return 0;
    k = min(k, n - k);
    __int128 r = 1;
    for (ll i = 1; i <= k; i++) r = r * (n - k + i) / i;
    return (ll)r;
}
