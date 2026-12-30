#include "troco.cpp"
// força bruta: enumera sequências/multiconjuntos recursivamente
ll seq_bruta(const vi& c, int x) {
    if (x == 0) return 1;
    ll r = 0;
    for (int m : c) if (m <= x) r += seq_bruta(c, x - m);
    return r;
}
ll comb_bruta(const vi& c, int i, int x) {
    if (x == 0) return 1;
    if (i == sz(c)) return 0;
    ll r = 0;
    for (int k = 0; k * c[i] <= x; k++) r += comb_bruta(c, i + 1, x - k * c[i]);
    return r;
}
int menor_bruta(const vi& c, int x) {
    if (x == 0) return 0;
    int r = 1000;
    for (int m : c) if (m <= x) r = min(r, 1 + menor_bruta(c, x - m));
    return r;
}
int main() {
    mt19937 rng(67);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 3, x = rng() % 18;
        set<int> s;
        while (sz(s) < n) s.insert(2 + rng() % 7);
        vi c(all(s));
        vi r = menor_troco(c, x);
        int b = menor_bruta(c, x);
        if (b >= 1000) assert(r == vi{-1});
        else {
            assert(sz(r) == b && accumulate(all(r), 0) == x);
            for (int m : r) assert(s.count(m));
        }
        assert(sequencias(c, x, LLONG_MAX) == seq_bruta(c, x));
        assert(combinacoes(c, x, LLONG_MAX) == comb_bruta(c, 0, x));
    }
    assert(sz(menor_troco({1, 3, 4}, 6)) == 2);  // 3 + 3 (o guloso dá 3)
    assert(sequencias({2, 3, 5}, 9, 1000000007) == 8);
    assert(combinacoes({2, 3, 5}, 9, 1000000007) == 3);
}
