// Verifica a divisão impressa; IMPOSSIBLE é comparado com a força bruta
// (todas as 2^n divisões).
#include "scripts/teste_solucao.hpp"
#include "cses-1668.cpp"
#undef main

int main() {
    mt19937 rng(1668);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 8 + 1;
        set<pii> es;
        int tent = rng() % 12;
        while (tent--) {
            int a = rng() % n, b = rng() % n;
            if (a != b) es.insert({min(a, b), max(a, b)});
        }
        string in = to_string(n) + " " + to_string(sz(es)) + "\n";
        for (auto [a, b] : es) in += to_string(a + 1) + " " + to_string(b + 1) + "\n";
        bool ok = false;
        for (int s = 0; s < (1 << n) && !ok; s++) {
            ok = true;
            for (auto [a, b] : es) ok &= ((s >> a & 1) != (s >> b & 1));
        }
        string out = roda(in);
        if (!ok) { assert(out == "IMPOSSIBLE\n"); continue; }
        istringstream is(out);
        vi c(n);
        for (int& x : c) is >> x, assert(x == 1 || x == 2);
        for (auto [a, b] : es) assert(c[a] != c[b]);
    }
}
