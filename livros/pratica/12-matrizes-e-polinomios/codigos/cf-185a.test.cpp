// Compara com a simulação e com a fórmula fechada 2^(n-1) (2^n + 1).
#include "scripts/teste_solucao.hpp"
#include "cf-185a.cpp"
#undef main

int main() {
    assert(roda("1\n") == "3\n" && roda("2\n") == "10\n" && roda("0\n") == "1\n");
    ll c = 1, b = 0;
    for (int n = 0; n <= 200; n++) {
        assert(roda(to_string(n) + "\n") == to_string(c) + "\n");
        ll nc = (3 * c + b) % MODM, nb = (c + 3 * b) % MODM;
        c = nc, b = nb;
    }
    auto p2 = [](ll e) {
        ll r = 1, x = 2;
        for (; e; e >>= 1, x = x * x % MODM) if (e & 1) r = r * x % MODM;
        return r;
    };
    for (ll n : {1000LL, 123456789012345LL, 1000000000000000000LL}) {
        ll f = p2(n - 1) * ((p2(n) + 1) % MODM) % MODM;
        assert(roda(to_string(n) + "\n") == to_string(f) + "\n");
    }
}
