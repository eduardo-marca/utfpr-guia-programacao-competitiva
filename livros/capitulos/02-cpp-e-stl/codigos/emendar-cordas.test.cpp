#include "emendar-cordas.cpp"
ll bruta(vll c) {                          // testa todas as ordens
    if (sz(c) <= 1) return 0;
    ll melhor = LLONG_MAX;
    for (int i = 0; i < sz(c); i++)
        for (int j = i + 1; j < sz(c); j++) {
            vll d;
            for (int k = 0; k < sz(c); k++)
                if (k != i && k != j) d.push_back(c[k]);
            d.push_back(c[i] + c[j]);
            melhor = min(melhor, c[i] + c[j] + bruta(d));
        }
    return melhor;
}
int main() {
    assert(emendar_cordas({4, 3, 2, 6}) == 29);
    mt19937 rng(5);
    for (int it = 0; it < 300; it++) {
        vll c(1 + rng() % 5);
        for (ll& x : c) x = 1 + rng() % 12;
        assert(emendar_cordas(c) == bruta(c));
    }
}
