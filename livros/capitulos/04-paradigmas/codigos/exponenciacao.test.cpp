#include "exponenciacao.cpp"
int main() {
    mt19937 rng(41);
    for (int t = 0; t < 2000; t++) {
        ll a = rng() % 1000, e = rng() % 200, m = 1 + rng() % 1000, r = 1 % m;
        for (int i = 0; i < e; i++) r = r * a % m;
        assert(pot(a, e, m) == r && pot_rec(a, e, m) == r);
    }
    const ll MOD = 1000000007;
    assert(pot(2, MOD - 1, MOD) == 1);            // pequeno teorema de Fermat
    assert(pot(3, 1000000000000000000LL, MOD) == pot_rec(3, 1000000000000000000LL, MOD));
    assert(pot(-2, 3, 7) == 6);                   // (-8) mod 7
}
