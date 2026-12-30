// Contra a remoção de cada habilidade.
#include "scripts/teste_solucao.hpp"
#include "final2026-f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 5000; rep++) {
        int n = rng() % 9 + 1, k = rng() % n + 1, r = n;
        vi a(n);
        string e = to_string(n) + "\n";
        for (int& x : a) x = rng() % k + 1, e += to_string(x) + " ";
        for (int x : a) {
            vi b;
            for (int y : a) if (y != x) b.push_back(y);
            int t = 0;
            for (int i = 1; i < sz(b); i++) t += b[i] != b[i - 1];
            r = min(r, t);
        }
        assert(roda(e) == to_string(r) + "\n");
    }
}
