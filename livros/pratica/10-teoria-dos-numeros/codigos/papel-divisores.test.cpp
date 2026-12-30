// Confere o exercício de papel "papel-divisores".
int main() {
    auto d = [](ll n) {
        ll c = 0;
        for (ll i = 1; i * i <= n; i++)
            if (n % i == 0) c += (i * i == n ? 1 : 2);
        return c;
    };
    auto s = [](ll n) {
        ll c = 0;
        for (ll i = 1; i <= n; i++) if (n % i == 0) c += i;
        return c;
    };
    // (a) 720 = 2^4 * 3^2 * 5: 5 * 3 * 2 = 30 divisores, soma 2418
    assert(d(720) == 30 && s(720) == 31 * 13 * 6 && s(720) == 2418);
    // (b) máximo de divisores até 1e6 e até 1e9
    ll best = 0;
    for (ll n = 1; n <= 1000000; n++) best = max(best, d(n));
    assert(best == 240 && d(720720) == 240);
    assert(d(735134400) == 1344);
    // (c) soma de d(i) para i <= 10 = soma de floor(10 / i) = 27
    ll t = 0, u = 0;
    for (int i = 1; i <= 10; i++) t += d(i), u += 10 / i;
    assert(t == 27 && u == 27);
    // (d) phi(36) = 12; mdc(k, 36) = 4 para phi(9) = 6 valores de k
    int c = 0, c4 = 0;
    for (int k = 1; k <= 36; k++) c += gcd(k, 36) == 1, c4 += gcd(k, 36) == 4;
    assert(c == 12 && c4 == 6);
}
