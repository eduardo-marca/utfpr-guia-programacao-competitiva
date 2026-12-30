// Compara com a força bruta O(n^2).
#include "scripts/teste_solucao.hpp"
#include "cf-1520d.cpp"
#undef main

int main() {
    assert(roda("3\n5\n2 3 1 5 6\n4\n1 2 3 4\n3\n3 2 1\n") == "6\n6\n0\n");
    mt19937 rng(1520);
    for (int it = 0; it < 1000; it++) {
        int t = rng() % 3 + 1;
        string in = to_string(t) + "\n", esp;
        while (t--) {
            int n = rng() % 10 + 1;
            vi a(n + 1);
            in += to_string(n) + "\n";
            for (int i = 1; i <= n; i++) a[i] = rng() % n + 1, in += to_string(a[i]) + " ";
            in += "\n";
            ll c = 0;
            for (int i = 1; i <= n; i++)
                for (int j = i + 1; j <= n; j++) c += (a[j] - a[i] == j - i);
            esp += to_string(c) + "\n";
        }
        assert(roda(in) == esp);
    }
    // todos iguais a i: n(n-1)/2 pares, que passa do int para n = 2e5
    string in = "1\n200000\n";
    for (int i = 1; i <= 200000; i++) in += to_string(i) + " ";
    assert(roda(in + "\n") == "19999900000\n");
}
