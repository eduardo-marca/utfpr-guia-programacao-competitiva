// Contra todos os subconjuntos de modelos.
#include "scripts/teste_solucao.hpp"
#include "final2024-d.cpp"
#undef main

int main() {
    assert(roda("3\n010\n101\n010\n") == "2\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 2000; rep++) {
        int n = al(1, 9), c = al(1, 4), r = 0;
        set<pii> s;
        while (sz(s) < min(n, c * c)) s.insert({al(1, c), al(1, c)});
        vector<pii> a(all(s));
        shuffle(all(a), rng);
        n = sz(a);
        string e = to_string(n) + "\n";
        auto choca = [&](int i, int j) {
            return i != j && (a[i].first == a[j].first ||
                              a[i].second == a[j].second);
        };
        for (int i = 0; i < n; i++, e += "\n")
            for (int j = 0; j < n; j++) e += '0' + choca(i, j);
        for (int m = 0; m < 1 << n; m++) {
            bool ok = true;
            for (int i = 0; i < n; i++)
                for (int j = 0; j < i; j++)
                    ok &= !((m >> i & 1) && (m >> j & 1) && choca(i, j));
            if (ok) r = max(r, __builtin_popcount(m));
        }
        assert(roda(e) == to_string(r) + "\n");
    }
}
