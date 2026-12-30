// Codeforces 1312D (Count the Arrays): vetores de tamanho n com valores
// em 1..m, exatamente um par de valores iguais, crescentes até o máximo
// e decrescentes depois. Resposta: C(m, n-1) (n-2) 2^(n-3), módulo
// 998244353. O(m).
int main() {
    const ll MOD = 998244353;
    ll n, m;
    cin >> n >> m;
    auto pot = [&](ll a, ll e) {
        ll r = 1;
        for (a %= MOD; e > 0; e >>= 1, a = a * a % MOD)
            if (e & 1) r = r * a % MOD;
        return r;
    };
    if (n == 2) {
        cout << 0 << '\n';      // o par igual ocupa tudo e não há pico
    } else {
        ll c = 1;               // C(m, n - 1) = prod (m - i) / (i + 1)
        for (ll i = 0; i < n - 1; i++)
            c = c * ((m - i) % MOD) % MOD * pot(i + 1, MOD - 2) % MOD;
        cout << c * ((n - 2) % MOD) % MOD * pot(2, n - 3) % MOD << '\n';
    }
}
