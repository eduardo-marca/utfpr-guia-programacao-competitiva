// Contra a regra literal: começa no dia l e sai no fim de algum dia.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-h.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

ll tenta(const vector<array<ll, 3>>& t, ll s, ll dia) {
    ll m = 0;
    for (auto [l, r, c] : t)
        for (ll e = l; l >= dia && e <= r; e++)
            m = max(m, s * (e - l + 1) - c + tenta(t, s, e + 1));
    return m;
}

int main() {
    mt19937 rng(62817);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(1, 5), s = al(1, 6);
        vector<array<ll, 3>> t(n);
        string e = lin(vi{n, s});
        for (auto& [l, r, c] : t) {
            l = al(1, 8), r = al(l, 8), c = al(1, 15);
            e += lin(vll{l, r, c});
        }
        assert(roda(e) == to_string(tenta(t, s, 1)) + "\n");
    }
}
