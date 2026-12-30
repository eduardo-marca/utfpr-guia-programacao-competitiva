// Compara com a contagem direta.
#include "scripts/teste_solucao.hpp"
#include "cf-1295d.cpp"
#undef main

int main() {
    string in, esp;
    int c = 0;
    for (ll m = 2; m <= 60; m++)
        for (ll a = 1; a < m; a++) {
            ll g = gcd(a, m), r = 0;
            for (ll x = 0; x < m; x++) r += gcd(a + x, m) == g;
            in += to_string(a) + " " + to_string(m) + "\n";
            esp += to_string(r) + "\n", c++;
        }
    assert(roda(to_string(c) + "\n" + in) == esp);
    // exemplo do texto: a = 4, m = 9 -> phi(9) = 6; a = 6, m = 10 -> phi(5)
    assert(roda("2\n4 9\n6 10\n") == "6\n4\n");
}
