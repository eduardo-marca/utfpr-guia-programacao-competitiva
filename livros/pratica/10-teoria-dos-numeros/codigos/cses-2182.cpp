// CSES 2182 (Divisor Analysis): número, soma e produto dos divisores de
// N = prod x_i^k_i, módulo p = 1e9+7. O produto usa expoentes módulo
// p - 1 (Fermat; nenhum x_i é múltiplo de p). O(n log k).
ll pot(ll a, ll e, ll m) {
    ll r = 1 % m;
    for (a %= m; e > 0; e >>= 1, a = a * a % m)
        if (e & 1) r = r * a % m;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll P = 1000000007;
    int n;
    cin >> n;
    ll num = 1, soma = 1, prod = 1;
    ll num_e = 1;                       // número de divisores mod (p - 1)
    for (int i = 0; i < n; i++) {
        ll x, k;
        cin >> x >> k;
        num = num * ((k + 1) % P) % P;
        // 1 + x + ... + x^k = (x^(k+1) - 1) / (x - 1)
        ll s = (pot(x, k + 1, P) - 1 + P) % P * pot(x - 1, P - 2, P) % P;
        soma = soma * s % P;
        // divisores de N' = N * x^k: cada divisor d de N vira d, dx, ...,
        // dx^k; produto novo = prod^(k+1) * x^(0+1+...+k) elevado a d(N)
        ll a = k, b = k + 1;            // 0 + 1 + ... + k = k(k+1)/2
        if (a % 2 == 0) a /= 2;
        else b /= 2;
        ll tri = (a % (P - 1)) * (b % (P - 1)) % (P - 1);
        prod = pot(prod, k + 1, P) * pot(pot(x, tri, P), num_e, P) % P;
        num_e = num_e * ((k + 1) % (P - 1)) % (P - 1);
    }
    cout << num << ' ' << soma << ' ' << prod << '\n';
}
