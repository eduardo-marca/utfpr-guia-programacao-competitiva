// Fibonacci, Zeckendorf, triplas e quadrados (seção 10.12).
#include "fibonacci.cpp"
#include "zeckendorf.cpp"
#include "triplas.cpp"
#include "quadrados.cpp"
int main() {
    for (ll m : {1LL, 2LL, 10LL, 1000000007LL, LLONG_MAX}) {
        __int128 a = 0, b = 1 % m;
        for (int n = 0; n < 2000; n++) {
            assert(fibonacci(n, m) == pll(a, b));
            __int128 c = (a + b) % m; a = b, b = c;
        }
    }
    assert(fibonacci(13, LLONG_MAX) == pll(233, 377));
    assert(fibonacci(92, LLONG_MAX).first == 7540113804746346429LL);
    // identidades citadas no texto
    auto F = [](ll n) { return fibonacci(n, LLONG_MAX).first; };
    for (int m = 1; m <= 40; m++) for (int n = 1; n <= 40; n++) {
        assert(F(m + n) == F(m) * F(n + 1) + F(m - 1) * F(n));
        assert(gcd(F(m), F(n)) == F(gcd(m, n)));
    }
    ll soma = 0;
    for (int n = 1; n <= 40; n++) {
        soma += F(n);
        assert(soma == F(n + 2) - 1 && F(n + 1) * F(n - 1) - F(n) * F(n) == (n % 2 ? -1 : 1));
    }
    // ladrilhos 1 e 2: F(n+1) maneiras de cobrir o comprimento n
    vll lad = {1, 1};
    for (int n = 2; n <= 40; n++) lad.push_back(lad[n - 1] + lad[n - 2]);
    for (int n = 0; n <= 40; n++) assert(lad[n] == F(n + 1));
    assert(lad[4] == 5);

    assert(zeckendorf(100) == vll({89, 8, 3}));
    vll f = {1, 2};
    while (sz(f) < 20) f.push_back(f[sz(f) - 1] + f[sz(f) - 2]);
    map<ll, int> formas;    // unicidade, por força bruta
    for (int mk = 1; mk < 1 << 15; mk++) if (!(mk & (mk >> 1))) {
        ll s = 0;
        for (int i = 0; i < 15; i++) if (mk >> i & 1) s += f[i];
        formas[s]++;
    }
    for (int n = 1; n < f[15]; n++) assert(formas[n] == 1);
    mt19937_64 rng(7);
    for (int t = 0; t < 20000; t++) {
        ll n = t < 10000 ? t + 1 : rng() % (ll)1e18 + 1;
        vll z = zeckendorf(n);
        assert(accumulate(all(z), 0LL) == n);
        for (int i = 0; i + 1 < sz(z); i++) assert(z[i] > z[i + 1] && 2 * z[i + 1] < z[i]);
    }

    for (int lim : {4, 5, 100, 500}) {
        set<array<ll, 3>> e;
        for (ll a = 1; a <= lim; a += 2) for (ll b = 2; b <= lim; b += 2) for (ll c = max(a, b); c <= lim; c++)
            if (a * a + b * b == c * c && gcd(a, b) == 1) e.insert({a, b, c});
        auto r = triplas(lim);
        assert(sz(r) == sz(e) && (set<array<ll, 3>>(all(r)) == e));
        if (lim == 100) assert(sz(r) == 16);
    }
    assert(com_cateto(1).first == -1 && com_cateto(2).first == -1);
    assert(com_cateto(7) == pll(24, 25) && com_cateto(8) == pll(15, 17));
    for (ll a : {3LL, 4LL, 5LL, 6LL, 1000LL, 999999999LL, 1000000000LL}) {
        auto [b, c] = com_cateto(a);
        assert(b > 0 && (__int128)a * a + (__int128)b * b == (__int128)c * c);
    }

    const int N = 3000;
    vi q2(N + 1), q3(N + 1);
    for (int x = 0; x * x <= N; x++) for (int y = 0; x * x + y * y <= N; y++) {
        q2[x * x + y * y] = 1;
        for (int z = 0; x * x + y * y + z * z <= N; z++) q3[x * x + y * y + z * z] = 1;
    }
    for (int n = 0; n <= N; n++) {
        auto [x, y] = dois_quadrados(n);
        assert((x >= 0) == q2[n] && (x < 0 || x * x + y * y == n));
        assert(tres_quadrados(n) == q3[n]);
        bool par = true;    // primos 3 mod 4 com expoente par
        for (int p = 2, m = n; n && m > 1; p++) { int e = 0; while (m % p == 0) m /= p, e++; if (p % 4 == 3 && e % 2) par = false; }
        assert(par == q2[n]);
    }
    for (int t = 0; t < 2000; t++) {
        ll n = t < 1000 ? t : t < 1900 ? rng() % (ll)1e7 : rng() % (ll)1e9;
        auto r = quatro_quadrados(n);
        ll s = 0;
        for (ll x : r) s += x * x;
        assert(s == n && r[1] >= 0);
        ll m = n, p = 1;
        while (m && m % 4 == 0) m /= 4, p *= 2;
        assert(r[0] <= (m % 8 == 7 ? p : 0));
    }
    for (int p : {2, 3, 5, 7, 11, 13, 6, 8, 9, 15}) {    // Wilson
        ll r = 1;
        for (int i = 1; i < p; i++) r = r * i % p;
        bool primo = p < 14 && p != 6 && p != 8 && p != 9;
        assert((r == p - 1) == primo);
    }
}
