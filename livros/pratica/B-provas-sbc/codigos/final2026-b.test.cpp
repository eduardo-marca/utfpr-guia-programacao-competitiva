// Contra todos os pares, com produtos vetoriais.
#include "scripts/teste_solucao.hpp"
#include "final2026-b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 3000; rep++) {
        ll d = rng() % 12 + 4;
        vector<array<ll, 3>> g;
        for (int t = 0; t < 12; t++) {
            ll x = rng() % (d - 1) + 1, y = rng() % 12 + 1, w = rng() % 9 + 1;
            bool ok = true;
            for (auto [a, b, c] : g)
                if (x * b == a * y || (d - x) * b == (d - a) * y) ok = false;
            if (ok) g.push_back({x, y, w});
        }
        if (sz(g) < 2) continue;
        string e = to_string(sz(g)) + " " + to_string(d) + "\n";
        ll r = 0;
        for (int i = 0; i < sz(g); i++) {
            auto [x, y, w] = g[i];
            e += to_string(x) + " " + to_string(y) + " " + to_string(w) + "\n";
            for (int j = 0; j < i; j++) {
                auto [a, b, c] = g[j];
                if ((y * a < b * x) != (y * (d - a) < b * (d - x))) r += w * c;
            }
        }
        assert(roda(e) == to_string(r) + "\n");
    }
}
