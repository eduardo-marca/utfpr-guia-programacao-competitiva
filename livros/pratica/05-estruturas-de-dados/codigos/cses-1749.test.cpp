// Compara com a simulação em vetor (erase), O(n^2).
#include "scripts/teste_solucao.hpp"
#include "cses-1749.cpp"
#undef main

int main() {
    assert(roda("5\n2 6 1 4 2\n3 1 3 1 1\n") == "1 2 2 6 4\n");
    mt19937 rng(1749);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 9 + 1;
        vi x(n);
        string in = to_string(n) + "\n", esp;
        for (int& v : x) v = rng() % 20 + 1, in += to_string(v) + " ";
        in += "\n";
        for (int j = 0; j < n; j++) {
            int p = rng() % sz(x) + 1;
            in += to_string(p) + " ";
            esp += to_string(x[p - 1]) + (j == n - 1 ? "\n" : " ");
            x.erase(x.begin() + p - 1);
        }
        assert(roda(in + "\n") == esp);
    }
}
