// Compara com a força bruta (todo comprimento alvo possível).
#include "scripts/teste_solucao.hpp"
#include "cses-1074.cpp"
#undef main

ll custo(const vll& p, ll x) {
    ll c = 0;
    for (ll v : p) c += abs(v - x);
    return c;
}

int main() {
    // exemplo do texto: ordenado 1 2 3 6 8 9; qualquer x em [3, 6] custa
    // 17, e sair desse intervalo piora (x = 2 custa 19)
    vll p = {8, 1, 6, 2, 9, 3};
    assert(custo(p, 3) == 17 && custo(p, 6) == 17 && custo(p, 2) == 19);
    assert(roda("6\n8 1 6 2 9 3\n") == "17\n");
    // a média não serve: para 1 1 1 1 10 a média é 2,8; x = 3 custa 15,
    // e a mediana x = 1 custa 9
    vll q = {1, 1, 1, 1, 10};
    assert(custo(q, 1) == 9 && custo(q, 3) == 15);
    mt19937 rng(1074);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 8 + 1;
        vll v(n);
        string in = to_string(n) + "\n";
        for (ll& x : v) x = rng() % 20 + 1, in += to_string(x) + " ";
        ll melhor = LLONG_MAX;
        for (ll x = 1; x <= 20; x++) melhor = min(melhor, custo(v, x));
        assert(roda(in + "\n") == to_string(melhor) + "\n");
    }
}
