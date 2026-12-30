// Contra a busca em todas as regiões.
#include "scripts/teste_solucao.hpp"
#include "final2026-i.cpp"
#undef main

int main() {
    mt19937 rng(1);
    int achou = 0;
    for (int rep = 0; rep < 3000; rep++) {
        int m = rep % 2 ? 12 : 30, q = 12;
        vector<array<int, 4>> g;
        for (int t = 0; t < 60 && sz(g) < 12; t++) {
            int a = rng() % m, b = rng() % m, c = rng() % m, d = rng() % m;
            if (a >= c || b >= d) continue;
            bool ok = true;
            for (auto [x, y, z, w] : g) {
                bool fora = c < x || z < a || d < y || w < b;
                bool den = x < a && c < z && y < b && d < w;
                bool con = a < x && z < c && b < y && w < d;
                if (!fora && !den && !con) ok = false;
            }
            if (ok) g.push_back({a, b, c, d});
        }
        if (g.empty()) continue;
        auto borda = [&](int x, int y) {
            for (auto [a, b, c, d] : g)
                if (a <= x && x <= c && b <= y && y <= d &&
                    (x == a || x == c || y == b || y == d)) return true;
            return false;
        };
        string e = to_string(sz(g)) + "\n", r, s;
        for (auto [a, b, c, d] : g)
            e += to_string(a) + " " + to_string(b) + " " + to_string(c) +
                 " " + to_string(d) + "\n";
        int feitas = 0;
        while (q--) {
            int x = rng() % m, y = rng() % m, k = rng() % 5;
            if (borda(x - k, y - k) || borda(x - k, y + k) ||
                borda(x + k, y - k) || borda(x + k, y + k)) continue;
            feitas++;
            s += to_string(x) + " " + to_string(y) + " " + to_string(k) + "\n";
            int melhor = -1, area = INT_MAX;
            for (int i = 0; i < sz(g); i++) {
                auto [a, b, c, d] = g[i];
                if (a <= x - k && x + k <= c && b <= y - k && y + k <= d &&
                    (c - a) * (d - b) < area)
                    area = (c - a) * (d - b), melhor = i + 1;
            }
            achou += melhor > 0;
            r += (melhor < 0 ? "*" : to_string(melhor)) + "\n";
        }
        if (feitas) assert(roda(e + to_string(feitas) + "\n" + s) == r);
    }
    assert(achou > 1000);
}
