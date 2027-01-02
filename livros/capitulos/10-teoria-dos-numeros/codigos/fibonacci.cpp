// Fibonacci por duplicação (fast doubling): devolve {F(n), F(n+1)} mod m,
// com F(0) = 0 e F(1) = 1. O(log n). n >= 0 e 1 <= m < 2^63.
// Sem módulo: F(92) é o último que cabe em ll.
pll fibonacci(ll n, ll m) {
    if (n == 0) return {0, 1 % m};
    auto [a, b] = fibonacci(n / 2, m);               // F(k), F(k+1)
    ll t = (2 * (__int128)b - a + m) % m;
    ll c = (__int128)a * t % m;                      // F(2k)
    ll d = ((__int128)a * a + (__int128)b * b) % m;  // F(2k+1)
    if (n % 2 == 0) return {c, d};
    return {d, ((__int128)c + d) % m};
}
