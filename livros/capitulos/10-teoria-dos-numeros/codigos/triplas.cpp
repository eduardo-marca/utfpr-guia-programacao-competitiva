// Triplas pitagóricas primitivas {a, b, c}: a^2 + b^2 = c^2, mdc 1, a
// ímpar, b par e c <= lim. Cada uma sai uma vez só. As outras triplas são
// {k a, k b, k c}, com k >= 2. O(lim log lim).
vector<array<ll, 3>> triplas(ll lim) {
    vector<array<ll, 3>> r;
    for (ll m = 2; m * m < lim; m++)
        for (ll n = m % 2 + 1; n < m && m * m + n * n <= lim; n += 2)
            if (gcd(m, n) == 1)          // n e m têm paridades diferentes
                r.push_back({m * m - n * n, 2 * m * n, m * m + n * n});
    return r;
}

// Os outros lados de um triângulo com cateto a: {b, c}, ou {-1, -1} se
// não existe (a <= 2). O(1). a <= 3e9.
pll com_cateto(ll a) {
    if (a <= 2) return {-1, -1};
    if (a % 2 == 1) return {(a * a - 1) / 2, (a * a + 1) / 2};
    return {a * a / 4 - 1, a * a / 4 + 1};
}
