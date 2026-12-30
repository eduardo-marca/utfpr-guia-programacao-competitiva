// Confere a saída em casos pequenos e os números citados no texto.
#include "scripts/teste_solucao.hpp"
#include "cses-1068.cpp"
#undef main

int main() {
    assert(roda("6\n") == "6 3 10 5 16 8 4 2 1\n");
    assert(roda("1\n") == "1\n");
    // menor n cuja sequência passa de INT_MAX, e o valor alcançado
    ll primeiro = -1, maior = 0, n_maior = 0, mais_longa = 0, n_longa = 0;
    for (ll n = 1; n <= 1000000; n++) {
        ll x = n, mx = n, len = 1;
        while (x != 1) x = x % 2 ? 3 * x + 1 : x / 2, mx = max(mx, x), len++;
        if (primeiro < 0 && mx > INT_MAX) primeiro = n, assert(mx == 2482111348LL);
        if (mx > maior) maior = mx, n_maior = n;
        if (len > mais_longa) mais_longa = len, n_longa = n;
    }
    assert(primeiro == 113383);
    assert(maior == 56991483520LL && n_maior == 704511);
    assert(mais_longa == 525 && n_longa == 837799);
    // a saída do maior caso tem 525 números e termina em 1
    string s = roda("837799\n");
    assert(count(all(s), ' ') == 524 && s.substr(sz(s) - 3) == " 1\n");
    // com int, o valor de 113383 ficaria negativo (o que o juiz veria)
    assert((int)(unsigned)2482111348LL < 0);
}
