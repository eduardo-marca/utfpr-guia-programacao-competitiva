// Compara com a soma direta para n pequeno e com identidades.
#include "scripts/teste_solucao.hpp"
#include "cses-1722.cpp"
#undef main

int main() {
    assert(roda("10\n") == "55\n");
    assert(roda("0\n") == "0\n");
    ll a = 0, b = 1;
    for (int n = 0; n <= 300; n++) {
        assert(roda(to_string(n) + "\n") == to_string(a) + "\n");
        ll c = (a + b) % MODM;
        a = b, b = c;
    }
    // F(2n) = F(n) (2 F(n+1) - F(n)), para n grande
    auto F = [&](ll n) { return stoll(roda(to_string(n) + "\n")); };
    ll n = 500000000000000000LL;
    ll fn = F(n), fn1 = F(n + 1);
    assert(F(2 * n) == fn * ((2 * fn1 - fn + MODM) % MODM) % MODM);
}
