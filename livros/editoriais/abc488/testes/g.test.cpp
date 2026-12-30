// Problema G: contra a soma direta (raiz inteira exata de i^2 * A), com
// n pequeno e todo A até 300, e com A grande.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

// Raiz inteira por busca binária, sem ponto flutuante.
ll raiz_lenta(__int128 x) {
    ll lo = 0, hi = 40000000000000;
    while (hi - lo > 1) {
        ll m = (lo + hi) / 2;
        if ((__int128)m * m <= x) lo = m;
        else hi = m;
    }
    return lo;
}

void confere(ll a, int ate) {
    ll soma = 0;
    string e = to_string(ate) + "\n", s;
    for (ll n = 1; n <= ate; n++) {
        soma = (soma + raiz_lenta((__int128)n * n * a)) % MOD;
        e += to_string(n) + " " + to_string(a) + "\n";
        s += to_string(soma) + "\n";
    }
    assert(roda(e) == s);
}

int main() {
    for (ll a = 1; a <= 300; a++) confere(a, 200);
    mt19937 rng(1);
    for (int caso = 0; caso < 100; caso++)
        confere(rng() % 1000000000 + 1, 2000);
    // Vizinhos de quadrados perfeitos: inclinação quase inteira.
    for (ll r : {1000LL, 31621LL, 31622LL})
        for (ll d : {-1, 0, 1}) confere(r * r + d, 2000);
    confere(2, 300000);
    confere(999999999, 300000);
}
