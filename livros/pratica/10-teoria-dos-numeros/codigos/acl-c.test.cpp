// Compara com a soma direta; confere o exemplo e o número de passos.
#include "scripts/teste_solucao.hpp"
#include "acl-c.cpp"
#undef main

int main() {
    assert(soma_pisos(2, 6, 10, 6) == 3 && soma_pisos(4, 10, 6, 3) == 3);
    // texto: no máximo uns 45 passos (pior caso: Fibonacci consecutivos)
    ll a = 1, b = 1, passos = 0;
    while (a + b <= 1000000000) swap(a, b), b += a;
    for (; a; passos++) swap(a, b), a %= b;
    assert(passos >= 40 && passos <= 45);
    mt19937 rng(3);
    for (int t = 0; t < 2000; t++) {
        ll n = rng() % 30 + 1, m = rng() % 40 + 1, x = rng() % m, y = rng() % m, s = 0;
        for (ll i = 0; i < n; i++) s += (x * i + y) / m;
        assert(roda("1\n" + to_string(n) + " " + to_string(m) + " " + to_string(x) + " " +
                    to_string(y) + "\n") == to_string(s) + "\n");
    }
}
