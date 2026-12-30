// Compara com a DP passo a passo (k pequeno).
#include "scripts/teste_solucao.hpp"
#include "cses-1723.cpp"
#undef main

int main() {
    assert(roda("3 4 8\n1 2\n2 3\n3 1\n3 2\n") == "2\n");
    mt19937 rng(1723);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 5 + 1, m = rng() % 10 + 1, k = rng() % 15 + 1;
        string in = to_string(n) + " " + to_string(m) + " " + to_string(k) + "\n";
        vector<pii> e(m);
        for (auto& [a, b] : e) {
            a = rng() % n + 1, b = rng() % n + 1;
            in += to_string(a) + " " + to_string(b) + "\n";
        }
        vll d(n + 1, 0);
        d[1] = 1;
        for (int s = 0; s < k; s++) {
            vll nd(n + 1, 0);
            for (auto [a, b] : e) nd[b] = (nd[b] + d[a]) % MODM;
            d = nd;
        }
        assert(roda(in) == to_string(d[n]) + "\n");
    }
}
