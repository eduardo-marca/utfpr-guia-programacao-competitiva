// Compara com a força bruta (todas as permutações) em entradas pequenas.
#include "scripts/teste_solucao.hpp"
#include "cf-276c.cpp"
#undef main

int main() {
    mt19937 rng(276);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 6 + 1, q = rng() % 5 + 1;
        vll a(n);
        string in = to_string(n) + " " + to_string(q) + "\n";
        for (ll& x : a) x = rng() % 10 + 1, in += to_string(x) + " ";
        in += "\n";
        vector<pii> qs(q);
        for (auto& [l, r] : qs) {
            l = rng() % n + 1, r = rng() % n + 1;
            if (l > r) swap(l, r);
            in += to_string(l) + " " + to_string(r) + "\n";
        }
        sort(all(a));
        ll melhor = 0;
        do {
            ll tot = 0;
            for (auto [l, r] : qs)
                for (int i = l - 1; i < r; i++) tot += a[i];
            melhor = max(melhor, tot);
        } while (next_permutation(all(a)));
        assert(roda(in) == to_string(melhor) + "\n");
    }
    // o máximo: n = q = 2e5, todos os valores 2e5, todas as consultas [1, n]
    string in = "200000 200000\n";
    for (int i = 0; i < 200000; i++) in += "200000 ";
    in += "\n";
    for (int i = 0; i < 200000; i++) in += "1 200000\n";
    assert(roda(in) == "8000000000000000\n");
}
