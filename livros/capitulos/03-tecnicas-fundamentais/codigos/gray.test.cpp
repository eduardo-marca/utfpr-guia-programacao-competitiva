#include "gray.cpp"
int main() {
    vll esperado = {0, 1, 3, 2, 6, 7, 5, 4};      // a tabela do texto
    for (int i = 0; i < 8; i++) assert(gray(i) == esperado[i]);
    for (int n = 1; n <= 14; n++) {
        set<ll> vistos;
        for (int i = 0; i < (1 << n); i++) {
            ll g = gray(i), h = gray((i + 1) % (1 << n));
            assert(__builtin_popcountll(g ^ h) == 1);
            assert(gray_inverso(g) == i);
            vistos.insert(g);
        }
        assert(sz(vistos) == 1 << n && *vistos.rbegin() == (1 << n) - 1);
        int m = 0, i = 0;
        subconjuntos_por_trocas(n, [&](int e) {
            m ^= 1 << e;
            assert(m == gray(++i));
        });
        assert(i == (1 << n) - 1);
    }
    mt19937_64 rng(1);
    for (int t = 0; t < 1000; t++) {
        ll x = rng() >> 2;
        assert(gray_inverso(gray(x)) == x && gray(gray_inverso(x)) == x);
    }
}
