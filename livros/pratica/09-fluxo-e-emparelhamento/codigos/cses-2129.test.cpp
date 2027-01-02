// Verifica que a designação é uma permutação, o custo impresso é o
// dela, e é o mínimo entre todas as permutações.
#include "scripts/teste_solucao.hpp"
#include "cses-2129.cpp"
#undef main

int main() {
    mt19937 rng(2129);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 7 + 1;
        vector<vll> a(n, vll(n));
        string in = to_string(n) + "\n";
        for (auto& l : a) {
            for (ll& x : l) x = rng() % 20 + 1, in += to_string(x) + " ";
            in += "\n";
        }
        if (t == 0) in = "4\n17 8 16 9\n7 15 12 19\n6 9 10 11\n14 7 13 10\n",
            a = {{17, 8, 16, 9}, {7, 15, 12, 19}, {6, 9, 10, 11}, {14, 7, 13, 10}},
            n = 4;
        vi p(n);
        iota(all(p), 0);
        ll best = LLONG_MAX;
        do {
            ll c = 0;
            for (int i = 0; i < n; i++) c += a[i][p[i]];
            best = min(best, c);
        } while (next_permutation(all(p)));
        if (t == 0) assert(best == 33);
        istringstream out(roda(in));
        ll c;
        out >> c;
        assert(c == best);
        set<int> usadas;
        ll soma = 0;
        for (int i = 0; i < n; i++) {
            int x, y;
            out >> x >> y;
            assert(x == i + 1 && usadas.insert(y).second);
            soma += a[x - 1][y - 1];
        }
        assert(soma == c);
    }
}
