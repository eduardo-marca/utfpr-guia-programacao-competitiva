// Compara com a enumeração das permutações distintas.
#include "scripts/teste_solucao.hpp"
#include "cses-1715.cpp"
#undef main

int main() {
    assert(roda("aabac\n") == "20\n");
    mt19937 rng(1715);
    for (int t = 0; t < 200; t++) {
        int n = rng() % 8 + 1;
        string s(n, 'a');
        for (char& ch : s) ch = 'a' + rng() % 3;
        string u = s;
        sort(all(u));
        ll k = 0;
        do k++; while (next_permutation(all(u)));
        assert(roda(s + "\n") == to_string(k) + "\n");
    }
}
