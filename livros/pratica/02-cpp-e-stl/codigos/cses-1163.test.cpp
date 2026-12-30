// Compara com a força bruta (ordena todas as posições a cada passo).
#include "scripts/teste_solucao.hpp"
#include "cses-1163.cpp"
#undef main

int main() {
    assert(roda("10 4\n4 7 2 5\n") == "6 4 3 3\n");
    mt19937 rng(1163);
    for (int t = 0; t < 2000; t++) {
        ll x = rng() % 20 + 2;
        int n = rng() % min<ll>(x - 1, 8) + 1;
        vll cand(x - 1);
        iota(all(cand), 1);
        shuffle(all(cand), rng);
        string in = to_string(x) + " " + to_string(n) + "\n", esp;
        vll ps = {0, x};
        for (int i = 0; i < n; i++) {
            in += to_string(cand[i]) + " ";
            ps.push_back(cand[i]);
            sort(all(ps));
            ll mx = 0;
            for (int j = 0; j + 1 < sz(ps); j++) mx = max(mx, ps[j + 1] - ps[j]);
            esp += to_string(mx) + (i + 1 < n ? " " : "\n");
        }
        assert(roda(in + "\n") == esp);
    }
}
