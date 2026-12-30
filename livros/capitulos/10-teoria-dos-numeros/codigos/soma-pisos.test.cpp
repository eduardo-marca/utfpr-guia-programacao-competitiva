#include "soma-pisos.cpp"
int main() {
    auto piso = [](ll a, ll b) { return a / b - (a % b < 0); };
    assert(soma_pisos(5, 7, 3, 2) == 4);             // texto
    assert(pontos_triangulo(2, 3, 12) == 19);        // texto
    mt19937_64 rng(23);
    for (int t = 0; t < 200000; t++) {
        ll n = rng() % 25, m = rng() % 30 + 1;
        ll a = (ll)(rng() % 101) - 50, b = (ll)(rng() % 101) - 50, s = 0;
        for (ll i = 0; i < n; i++) s += piso(a * i + b, m);
        assert(soma_pisos(n, m, a, b) == s);
        ll r = rng() % m, c = 0;
        for (ll i = 0; i < n; i++) c += ((a * i + b) % m + m) % m <= r;
        assert(restos_ate(n, m, a, b, r) == c);
        ll p = rng() % 9 + 1, q = rng() % 9 + 1, k = rng() % 40, z = 0;
        for (ll x = 0; x * p <= k; x++) for (ll y = 0; x * p + y * q <= k; y++) z++;
        assert(pontos_triangulo(p, q, k) == z);
    }
    for (int t = 0; t < 200; t++) {                  // valores grandes
        ll n = rng() % 100000 + 1, m = rng() % 1000000000 + 1;
        ll a = rng() % 1000000000, b = rng() % 1000000000, s = 0;
        for (ll i = 0; i < n; i++) s += (a * i + b) / m;
        assert(soma_pisos(n, m, a, b) == s);
    }
}
