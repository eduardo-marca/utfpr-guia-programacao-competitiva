// Contra todos os pontos de uma área pequena.
#include "scripts/teste_solucao.hpp"
#include "final2023-g.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 3000; rep++) {
        int m = 6, x0 = rng() % m, y0 = rng() % m, n = rng() % 4 + 1;
        set<pii> t;
        // Metade das vezes, torres todas do mesmo lado do usuário.
        while (sz(t) < n) {
            int x = rng() % m, y = rng() % m;
            if (rep % 2) x = -x, y = -y;
            t.insert({x, y});
        }
        string e = to_string(n) + "\n", r;
        for (auto [x, y] : t)
            e += to_string(x) + " " + to_string(y) + " " +
                 to_string(abs(x - x0) + abs(y - y0)) + "\n";
        for (int x = -40; x <= 40; x++)
            for (int y = -40; y <= 40; y++) {
                bool ok = true;
                for (auto [a, b] : t)
                    ok &= abs(x - a) + abs(y - b) ==
                          abs(x0 - a) + abs(y0 - b);
                if (ok) r += to_string(x) + " " + to_string(y) + "\n";
            }
        assert(roda(e) == r);
    }
}
