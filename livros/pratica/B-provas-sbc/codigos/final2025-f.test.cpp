// Confere o erro e os primos (números que cabem em 128 bits).
#include "scripts/teste_solucao.hpp"
#include "final2025-f.cpp"
#undef main

int main() {
    assert(roda("520\n") == "3\n2 3\n5 1\n13 1\n");
    using U = unsigned __int128;
    mt19937_64 rng(2026);
    for (int rep = 0; rep < 1500; rep++) {
        U x = 2 + (((U)rng() << 64 | rng()) >> (2 + rng() % 124));
        string s;
        for (auto y = x; y; y /= 10) s += '0' + int(y % 10);
        reverse(all(s));
        istringstream in(roda(s + "\n"));
        int k;
        in >> k;
        U y = 1;
        while (k--) {
            ll p, e;
            in >> p >> e;
            for (ll d = 2; d * d <= p; d++) assert(p % d);
            while (e--) y *= p;
        }
        assert(y <= x && x - y <= x / 1000000000);
    }
}
