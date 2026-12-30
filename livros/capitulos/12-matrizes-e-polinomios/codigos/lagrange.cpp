// Interpolação de Lagrange módulo primo P: valor em X do único polinômio
// de grau < n que passa pelos n pontos (x[i], y[i]), com x distintos.
// lagrange: pontos quaisquer, O(n^2 + n log P).
// lagrange_consec: pontos x = 0, 1, ..., n-1 (só y), O(n + log P).
// X pode ser enorme (até 1e18): só X mod P importa. Valores em [0, P).
ll pot_mod(ll a, ll e, ll P) {                  // o mesmo do Cap. 10
    ll r = 1;
    for (a %= P; e > 0; e >>= 1, a = a * a % P)
        if (e & 1) r = r * a % P;
    return r;
}
ll lagrange(const vll& x, const vll& y, ll X, ll P) {
    int n = sz(x);
    ll res = 0;
    X %= P;
    for (int i = 0; i < n; i++) {
        ll num = 1, den = 1;                    // prod (X-x_j) / (x_i-x_j)
        for (int j = 0; j < n; j++) if (j != i) {
            num = num * ((X - x[j]) % P + P) % P;
            den = den * ((x[i] - x[j]) % P + P) % P;
        }
        res = (res + y[i] * num % P * pot_mod(den, P - 2, P)) % P;
    }
    return res;
}
ll lagrange_consec(const vll& y, ll X, ll P) {
    int n = sz(y);
    X %= P;
    if (X < n) return y[X];
    vll pre(n + 1, 1), suf(n + 1, 1), fi(n, 1);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] * ((X - i) % P) % P;
    for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] * ((X - i) % P) % P;
    ll f = 1;                                   // fi[i] = 1 / i!
    for (int i = 1; i < n; i++) f = f * i % P;
    fi[n - 1] = pot_mod(f, P - 2, P);
    for (int i = n - 1; i > 0; i--) fi[i - 1] = fi[i] * i % P;
    ll res = 0;
    for (int i = 0; i < n; i++) {
        // denominador: prod_{j != i} (i - j) = i! (n-1-i)! (-1)^(n-1-i)
        ll t = y[i] * (pre[i] * suf[i + 1] % P) % P;
        t = t * (fi[i] * fi[n - 1 - i] % P) % P;
        res = (n - 1 - i) % 2 ? (res - t + P) % P : (res + t) % P;
    }
    return res;
}
