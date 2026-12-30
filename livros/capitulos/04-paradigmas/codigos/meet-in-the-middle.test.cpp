#include "meet-in-the-middle.cpp"
int main() {
    mt19937 rng(29);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 15;
        vll a(n);
        for (ll& v : a) v = 1 + rng() % 8;
        ll x = rng() % 40, cnt = 0;
        for (int m = 0; m < (1 << n); m++) {
            ll s = 0;
            for (int i = 0; i < n; i++) if (m >> i & 1) s += a[i];
            cnt += s == x;
        }
        assert(contar_subconjuntos_soma(a, x) == cnt);
    }
    vll a(40, 1);  // todos os 2^40 subconjuntos: C(40, 20) com soma 20
    assert(contar_subconjuntos_soma(a, 20) == 137846528820LL);
}
