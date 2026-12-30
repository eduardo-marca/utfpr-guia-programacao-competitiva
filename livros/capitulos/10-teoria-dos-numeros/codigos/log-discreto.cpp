#include "inverso.cpp"
// Logaritmo discreto (baby-step giant-step): menor x >= 0 com
// a^x = b (mod m), ou -1 se não existe. m >= 1 qualquer (a e m não
// precisam ser coprimos). O(sqrt m) operações com hash. m <= ~1e9.
ll log_discreto(ll a, ll b, ll m) {
    a %= m, b %= m;
    ll k = 1 % m, extra = 0, g;
    // fase 1: enquanto mdc(a, m) > 1, divide a equação k a^x = b por g
    while ((g = gcd(a, m)) > 1) {
        if (b == k) return extra;               // x = extra já serve
        if (b % g) return -1;
        b /= g, m /= g, extra++;
        k = k * (a / g) % m;
    }
    // fase 2: a coprimo com m; resolve a^y = b * k^(-1), x = y + extra
    b = b * inverso(k, m) % m;
    if (m == 1) return extra;
    ll n = sqrtl(m) + 1;
    unordered_map<ll, ll> bebe;                 // a^j -> menor j < n
    ll aj = 1;
    for (ll j = 0; j < n; j++, aj = aj * a % m)
        if (!bebe.count(aj)) bebe[aj] = j;
    ll passo = inverso(aj, m), cur = b;         // aj = a^n; passo = a^(-n)
    for (ll i = 0; i <= n; i++, cur = cur * passo % m) {
        auto it = bebe.find(cur);               // b * a^(-in) = a^j
        if (it != bebe.end()) return i * n + it->second + extra;
    }
    return -1;
}
