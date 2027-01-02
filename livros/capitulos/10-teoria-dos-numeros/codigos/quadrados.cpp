// n = x^2 + y^2 com x <= y, ou {-1, -1} se não existe. Dois ponteiros,
// O(raiz de n). 0 <= n <= 1e18.
pll dois_quadrados(ll n) {
    ll x = 0, y = sqrtl((ld)n) + 1;
    while (x <= y) {
        ll s = x * x + y * y;
        if (s == n) return {x, y};
        if (s < n) x++;
        else y--;
    }
    return {-1, -1};
}

// n é soma de três quadrados? Só não é se n = 4^u (8v + 7). O(log n).
bool tres_quadrados(ll n) {
    while (n > 0 && n % 4 == 0) n /= 4;
    return n % 8 != 7;
}

// n = a^2 + b^2 + c^2 + d^2 (sempre existe). Escolhe a de modo que o
// resto seja soma de três quadrados (se n = 4^u (8v + 7), a <= 2^u) e
// procura b. Rápido para n <= 1e9.
array<ll, 4> quatro_quadrados(ll n) {
    ll a = 0;
    while (!tres_quadrados(n - a * a)) a++;
    n -= a * a;
    for (ll b = sqrtl((ld)n); ; b--) {
        if (b * b > n) continue;
        auto [c, d] = dois_quadrados(n - b * b);
        if (c >= 0) return {a, b, c, d};
    }
}
