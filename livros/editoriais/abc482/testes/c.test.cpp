// Problema C: contra a contagem direta; depois, um caso de tamanho máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int h = rng() % 6 + 1, w = rng() % 6 + 1;
        vector<pair<int, int>> cel;
        for (int i = 1; i <= h; i++)
            for (int j = 1; j <= w; j++) cel.push_back({i, j});
        shuffle(cel.begin(), cel.end(), rng);
        cel.resize(rng() % cel.size() + 1);
        int q = 20;
        ostringstream e, s;
        e << h << ' ' << w << ' ' << cel.size() << ' ' << q << '\n';
        for (auto [i, j] : cel) e << i << ' ' << j << '\n';
        while (q--) {
            int tipo = rng() % 2 + 1, lim = tipo == 1 ? h : w;
            int a = rng() % lim + 1, b = rng() % lim + 1, total = 0;
            if (a > b) swap(a, b);
            for (auto [i, j] : cel) {
                int x = tipo == 1 ? i : j;
                total += a <= x && x <= b;
            }
            e << tipo << ' ' << a << ' ' << b << '\n';
            s << total << '\n';
        }
        assert(roda(e.str()) == s.str());
    }

    // N = Q = 3 * 10^5, com as peças na diagonal de uma grade enorme.
    int n = 300000;
    ostringstream e, s;
    e << "1000000000 1000000000 " << n << ' ' << n << '\n';
    for (int i = 1; i <= n; i++) e << 3000 * i << ' ' << 3000 * i << '\n';
    for (int i = 0; i < n; i++) {
        int a = rng() % 1000000000 + 1, b = rng() % 1000000000 + 1;
        if (a > b) swap(a, b);
        e << i % 2 + 1 << ' ' << a << ' ' << b << '\n';
        s << min(n, b / 3000) - min(n, (a - 1) / 3000) << '\n';
    }
    assert(roda(e.str()) == s.str());
}
