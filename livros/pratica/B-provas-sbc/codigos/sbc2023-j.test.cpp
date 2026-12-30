// Contra todos os candidatos em O(N^4): centros de todos os trios, cortes de
// todas as mediatrizes com as bordas e cantos, cada um com a distância ao
// jogador mais próximo.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-j.cpp"
#undef main

ld forca(ld x1, ld y1, ld x2, ld y2, const vector<pll>& p) {
    ld res = 0;
    auto testa = [&](ld x, ld y) {
        if (x < x1 || x > x2 || y < y1 || y > y2) return;
        ld d = 1e18;
        for (auto [a, b] : p) d = min(d, hypotl(x - (ld)a, y - (ld)b));
        res = max(res, d);
    };
    for (ld x : {x1, x2}) for (ld y : {y1, y2}) testa(x, y);
    int n = sz(p);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            // mediatriz: a x + b y = c
            auto reta = [&](int u, int v) {
                ld a = 2 * (ld)(p[v].first - p[u].first);
                ld b = 2 * (ld)(p[v].second - p[u].second);
                ld c = 0;
                for (auto [k, s] : {pii(v, 1), pii(u, -1)})
                    c += s * (ld)(p[k].first * p[k].first
                                  + p[k].second * p[k].second);
                return array<ld, 3>{a, b, c};
            };
            auto [a, b, c] = reta(i, j);
            if (b != 0) for (ld x : {x1, x2}) testa(x, (c - a * x) / b);
            if (a != 0) for (ld y : {y1, y2}) testa((c - b * y) / a, y);
            for (int k = j + 1; k < n; k++) {
                auto [d, e, f] = reta(i, k);
                ld det = a * e - b * d;
                if (det != 0) testa((c * e - b * f) / det, (a * f - c * d) / det);
            }
        }
    return res;
}

int main() {
    mt19937 rng(2023);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 6000; rep++) {
        int lim = rep % 3 == 0 ? 3 : rep % 3 == 1 ? 12 : 100000;
        int x1 = al(-lim, lim - 1), x2 = al(x1 + 1, lim);
        int y1 = al(-lim, lim - 1), y2 = al(y1 + 1, lim);
        int n = al(1, 11);
        vector<pll> p(n);
        for (auto& [x, y] : p) x = al(x1, x2), y = al(y1, y2);
        if (rep % 7 == 0) for (auto& [x, y] : p) y = y1;    // colineares
        ostringstream ent;
        vector<pii> v = {{x1, y1}, {x2, y1}, {x1, y2}, {x2, y2}};
        shuffle(all(v), rng);
        for (auto [x, y] : v) ent << x << ' ' << y << '\n';
        ent << n << '\n';
        for (auto [x, y] : p) ent << x << ' ' << y << '\n';
        ld a = stold(roda(ent.str())), b = forca(x1, y1, x2, y2, p);
        assert(fabsl(a - b) < 1e-6 * max((ld)1, b));
    }
    // grade cheia: muitos pontos num mesmo círculo
    for (int k = 1; k <= 12; k++) {
        ostringstream ent;
        ent << "0 0\n0 " << k << '\n' << k << ' ' << k << '\n' << k << " 0\n";
        ent << (k + 1) * (k + 1) << '\n';
        for (int i = 0; i <= k; i++)
            for (int j = 0; j <= k; j++) ent << i << ' ' << j << '\n';
        assert(fabsl(stold(roda(ent.str())) - sqrtl(0.5L)) < 1e-8);
    }
}
