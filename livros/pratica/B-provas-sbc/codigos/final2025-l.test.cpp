// Contra o teste de cada par, com frações exatas.
#include "scripts/teste_solucao.hpp"
#include "final2025-l.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 3000; rep++) {
        int n = al(2, 9), a = al(1, 2), b = al(-5, 5), r = 0;
        int lim = rep % 2 ? 4 : 10;
        set<pii> s;
        while (sz(s) < n) s.insert({al(-lim, lim), al(-lim, lim)});
        string e = lin(vi{n, a, b});
        for (auto [m, c] : s) e += lin(vi{m, c});
        for (auto [m, c] : s)
            for (auto [p, d] : s) {
                if (m <= p) continue;              // cada par, uma vez
                // x = (d - c) / (m - p); y = m x + c; y > a x^2 + b?
                int u = d - c, v = m - p;
                r += m * u * v + c * v * v > a * u * u + b * v * v;
            }
        assert(roda(e) == to_string(r) + "\n");
    }
}
