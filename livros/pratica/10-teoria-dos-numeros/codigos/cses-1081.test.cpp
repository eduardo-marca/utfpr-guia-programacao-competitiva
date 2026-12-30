// Compara com a força bruta O(n^2).
#include "scripts/teste_solucao.hpp"
#include "cses-1081.cpp"
#undef main

int main() {
    assert(roda("5\n3 14 15 7 9\n") == "7\n");
    assert(roda("2\n1000000 1000000\n") == "1000000\n");
    mt19937 rng(1081);
    for (int t = 0; t < 30; t++) {
        int n = rng() % 20 + 2;
        vi x(n);
        string in = to_string(n) + "\n";
        for (int& v : x) v = rng() % (t < 20 ? 50 : 1000000) + 1, in += to_string(v) + " ";
        int g = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) g = max(g, gcd(x[i], x[j]));
        assert(roda(in + "\n") == to_string(g) + "\n");
    }
}
