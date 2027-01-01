#include "busca-binaria.cpp"
int main() {
    mt19937 rng(19);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 15;
        vll a(n);
        for (ll& v : a) v = rng() % 20;
        sort(all(a));
        ll x = (ll)(rng() % 24) - 2;
        assert(primeiro_maior_igual(a, x) == lower_bound(all(a), x) - a.begin());
        vll k(1 + rng() % 4);
        for (ll& v : k) v = 1 + rng() % 6;
        ll prod = 1 + rng() % 30, T = 0;
        while (true) {
            ll f = 0;
            for (ll v : k) f += T / v;
            if (f >= prod) break;
            T++;
        }
        assert(tempo_minimo(k, prod) == T);
    }
    for (ll n = 0; n <= 300; n++) {
        ll r = ultimo_verdadeiro(0, n, [&](ll x) { return x * x <= n; });
        assert(r * r <= n && (r + 1) * (r + 1) > n);
    }
    assert(tempo_minimo({3, 2, 5}, 7) == 8);
    assert(tempo_minimo({1000000000}, 1000000000) == 1000000000000000000LL);
    double r = primeiro_verdadeiro_real(0, 2, [](double m) { return m * m >= 2; });
    assert(fabs(r - sqrt(2.0)) < 1e-12);
}
