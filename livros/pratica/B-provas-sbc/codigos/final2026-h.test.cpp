// Contra a ordenação dos anos max(Y, V + Y - H).
#include "scripts/teste_solucao.hpp"
#include "final2026-h.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 3000; rep++) {
        int n = rng() % 8 + 1, q = 10;
        ll m = rep % 3 ? 10 : 1000000000;
        vector<pll> a(n);
        string e = to_string(n) + "\n", r;
        for (auto& [y, h] : a) {
            y = rng() % m + 1, h = rng() % m + 1;
            e += to_string(y) + " " + to_string(h) + "\n";
        }
        e += to_string(q) + "\n";
        while (q--) {
            ll k = rng() % n + 1, v = rng() % (2 * m) + 1;
            if (rng() % 10 == 0) v = 1000000000000000000;
            vll t;
            for (auto [y, h] : a) t.push_back(max(y, v + y - h));
            sort(all(t));
            e += to_string(k) + " " + to_string(v) + "\n";
            r += to_string(t[k - 1]) + "\n";
        }
        assert(roda(e) == r);
    }
}
