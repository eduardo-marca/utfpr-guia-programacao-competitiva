// Compara com a força bruta O(n^2).
#include "scripts/teste_solucao.hpp"
#include "cses-2417.cpp"
#undef main

int main() {
    assert(roda("8\n5 4 20 1 16 17 5 15\n") == "19\n");
    // exemplo do texto: 2, 3, 4, 6 -> pares coprimos (2,3) e (3,4)
    assert(roda("4\n2 3 4 6\n") == "2\n");
    mt19937 rng(2417);
    for (int t = 0; t < 30; t++) {
        int n = rng() % 30 + 1;
        vi x(n);
        string in = to_string(n) + "\n";
        for (int& v : x) v = t < 20 ? rng() % 30 + 1 : rng() % 1000000 + 1,
                         in += to_string(v) + " ";
        ll c = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) c += gcd(x[i], x[j]) == 1;
        assert(roda(in + "\n") == to_string(c) + "\n");
    }
}
