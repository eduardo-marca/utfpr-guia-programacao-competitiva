// Inverso modular.

// (1) Por Euclides estendido: funciona para qualquer m >= 2 com
//     mdc(a, m) = 1 (m não precisa ser primo). Devolve -1 se não existe.
//     O(log m).
ll inverso(ll a, ll m) {
    ll x0 = 1, x1 = 0, r0 = ((a % m) + m) % m, r1 = m;  // Euclides iterativo
    while (r1 != 0) {
        ll q = r0 / r1;
        tie(r0, r1) = make_pair(r1, r0 - q * r1);
        tie(x0, x1) = make_pair(x1, x0 - q * x1);
    }
    if (r0 != 1) return -1;                 // mdc(a, m) != 1
    return ((x0 % m) + m) % m;
}

// (2) Inversos de 1..n módulo um primo p > n, em O(n) no total:
//     p = (p / i) * i + p % i  =>  inv[i] = -(p / i) * inv[p % i].
vll inversos_ate(int n, ll p) {
    vll inv(n + 1);
    inv[1] = 1;
    for (int i = 2; i <= n; i++) inv[i] = (p - (p / i) * inv[p % i] % p) % p;
    return inv;
}
