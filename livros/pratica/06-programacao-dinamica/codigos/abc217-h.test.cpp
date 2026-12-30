// Compara com a DP por posição (|x| <= tempo).
#include "scripts/teste_solucao.hpp"
#include "abc217-h.cpp"
#undef main

int main() {
    mt19937 rng(217);
    for (int k = 0; k < 500; k++) {
        int n = rng() % 6 + 1, t = 0;
        const int M = 40;
        vll f(2 * M + 1, 1e15);
        f[M] = 0;
        string in = to_string(n) + "\n";
        for (int i = 0; i < n; i++) {
            int dt = rng() % 5 + 1, d = rng() % 2, x = (int)(rng() % 31) - 15;
            t += dt;
            in += to_string(t) + " " + to_string(d) + " " + to_string(x) + "\n";
            while (dt--) {
                vll g = f;
                for (int p = 0; p <= 2 * M; p++) {
                    if (p) g[p] = min(g[p], f[p - 1]);
                    if (p < 2 * M) g[p] = min(g[p], f[p + 1]);
                }
                f = g;
            }
            for (int p = 0; p <= 2 * M; p++)
                f[p] += d ? max(0, p - M - x) : max(0, x - p + M);
        }
        assert(roda(in) == to_string(*min_element(all(f))) + "\n");
    }
}
