#include "mdc.cpp"
#include "euclides-estendido.cpp"
int main() {
    mt19937_64 rng(109);
    for (int t = 0; t < 100000; t++) {
        ll a = rng() % 1000000, b = rng() % 1000000;
        assert(mdc(a, b) == gcd(a, b));
        if (a && b) assert(mmc(a, b) == lcm(a, b));
        ll x, y, g = ext_gcd(a, b, x, y);
        assert(g == gcd(a, b) && a * x + b * y == g);
        ll A = (ll)(rng() % 201) - 100, B = (ll)(rng() % 201) - 100, C = (ll)(rng() % 2001) - 1000;
        if (A == 0 && B == 0) continue;
        bool ok = diofantina(A, B, C, x, y);
        assert(ok == (C % gcd(A, B) == 0));
        if (ok) assert(A * x + B * y == C);
    }
}
