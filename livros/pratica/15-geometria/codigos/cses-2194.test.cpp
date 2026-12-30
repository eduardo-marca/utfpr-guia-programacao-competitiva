// Compara com todos os pares, inclusive com pontos repetidos (resposta 0).
#include "scripts/teste_solucao.hpp"
#include "cses-2194.cpp"
#undef main

int main() {
    assert(roda("4\n2 1\n4 4\n1 2\n6 3\n") == "2\n");
    mt19937 rng(2194);
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 30 + 2;
        ll C = t % 3 ? 1000000000 : 20;
        vector<pll> p(n);
        string in = to_string(n) + "\n";
        for (auto& [x, y] : p) {
            x = (ll)(rng() % (2 * C + 1)) - C, y = (ll)(rng() % (2 * C + 1)) - C;
            in += to_string(x) + " " + to_string(y) + "\n";
        }
        ll best = LLONG_MAX;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                ll dx = p[i].first - p[j].first, dy = p[i].second - p[j].second;
                best = min(best, dx * dx + dy * dy);
            }
        assert(roda(in) == to_string(best) + "\n");
    }
}
