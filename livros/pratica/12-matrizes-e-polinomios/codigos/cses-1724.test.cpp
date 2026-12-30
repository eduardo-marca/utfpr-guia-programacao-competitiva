// Compara com a DP passo a passo (k pequeno), inclusive sem passeio.
#include "scripts/teste_solucao.hpp"
#include "cses-1724.cpp"
#undef main

int main() {
    assert(roda("3 4 8\n1 2 5\n2 3 4\n3 1 1\n3 2 2\n") == "27\n");
    mt19937 rng(1724);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 5 + 1, m = rng() % 8 + 1, k = rng() % 12 + 1;
        string in = to_string(n) + " " + to_string(m) + " " + to_string(k) + "\n";
        vector<array<ll, 3>> e(m);
        for (auto& [a, b, c] : e) {
            a = rng() % n + 1, b = rng() % n + 1, c = rng() % 1000000000 + 1;
            in += to_string(a) + " " + to_string(b) + " " + to_string(c) + "\n";
        }
        const ll INF = LLONG_MAX / 4;
        vll d(n + 1, INF);
        d[1] = 0;
        for (int s = 0; s < k; s++) {
            vll nd(n + 1, INF);
            for (auto [a, b, c] : e)
                if (d[a] < INF) nd[b] = min(nd[b], d[a] + c);
            d = nd;
        }
        assert(roda(in) == to_string(d[n] >= INF ? -1 : d[n]) + "\n");
    }
}
