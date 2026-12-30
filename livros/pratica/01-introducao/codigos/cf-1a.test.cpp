// Compara com a contagem direta e confere os números do texto.
#include "scripts/teste_solucao.hpp"
#include "cf-1a.cpp"
#undef main

int main() {
    for (ll n = 1; n <= 20; n++)
        for (ll m = 1; m <= 20; m++)
            for (ll a = 1; a <= 7; a++) {
                ll ln = 0, lm = 0;
                while (ln * a < n) ln++;
                while (lm * a < m) lm++;
                assert(roda(to_string(n) + " " + to_string(m) + " " +
                            to_string(a) + "\n") == to_string(ln * lm) + "\n");
            }
    assert(roda("7 10 3\n") == "12\n");
    // pior caso: a = 1, n = m = 1e9 -> 1e18, que não cabe em int
    assert(roda("1000000000 1000000000 1\n") == "1000000000000000000\n");
    // ceil com double erra: 1e18 não tem representação exata perto dali
    assert((ll)(double)999999999999999999LL != 999999999999999999LL);
}
