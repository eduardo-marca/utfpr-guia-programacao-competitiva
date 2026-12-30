// Compara com a DP direta por número de pilhas e XOR.
#include "scripts/teste_solucao.hpp"
#include "abc212-h.cpp"
#undef main

int main() {
    assert(roda("2 2\n1 2\n") == "4\n");
    assert(roda("7 1\n5\n") == "4\n");      // só pilhas em número ímpar
    mt19937 rng(212);
    for (int t = 0; t < 40; t++) {
        int n = rng() % 12 + 1, k = rng() % 15 + 1;
        vi v(15);
        iota(all(v), 1), shuffle(all(v), rng), v.resize(k);
        string in = to_string(n) + " " + to_string(k) + "\n";
        for (int x : v) in += to_string(x) + " ";
        vll f(16, 0);
        f[0] = 1;
        ll r = 0;
        while (n--) {
            vll g(16, 0);
            for (int x = 0; x < 16; x++)
                for (int y : v) g[x ^ y] = (g[x ^ y] + f[x]) % MB;
            f = g;
            for (int x = 1; x < 16; x++) r += f[x];
        }
        assert(roda(in) == to_string(r % MB) + "\n");
    }
}
