// Compara com a força bruta O(n^3).
#include "scripts/teste_solucao.hpp"
#include "cf-61e.cpp"
#undef main

int main() {
    assert(roda("5\n5 2 4 1 3\n") == "3\n");
    mt19937 rng(61);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 9 + 3;
        vi a(n);
        iota(all(a), 1);
        shuffle(all(a), rng);
        string in = to_string(n) + "\n";
        for (int& x : a) x = x * 1000 + 7, in += to_string(x) + " ";
        ll c = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                for (int k = j + 1; k < n; k++) c += a[i] > a[j] && a[j] > a[k];
        assert(roda(in + "\n") == to_string(c) + "\n");
    }
    // pior caso: n = 1e6 decrescente, C(n, 3) cabe em long long
    string in = "1000000\n";
    for (int i = 1000000; i >= 1; i--) in += to_string(i) + " ";
    assert(roda(in + "\n") == "166666166667000000\n");
}
