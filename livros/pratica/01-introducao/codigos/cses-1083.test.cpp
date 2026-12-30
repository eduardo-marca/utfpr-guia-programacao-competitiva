// Compara com uma marcação dos presentes, inclusive no maior caso.
#include "scripts/teste_solucao.hpp"
#include "cses-1083.cpp"
#undef main

int main() {
    mt19937 rng(1083);
    for (int t = 0; t < 500; t++) {
        int n = (t < 400) ? rng() % 10 + 2 : 200000;
        vi p(n);
        iota(all(p), 1);
        shuffle(all(p), rng);
        string in = to_string(n) + "\n";
        for (int i = 0; i < n - 1; i++) in += to_string(p[i]) + " ";
        assert(roda(in + "\n") == to_string(p[n - 1]) + "\n");
    }
    // n(n+1) passa de INT_MAX a partir de n = 46341
    assert(46340LL * 46341 <= INT_MAX && 46341LL * 46342 > INT_MAX);
    // e a soma 1 + ... + n, a partir de n = 65536
    assert(65535LL * 65536 / 2 <= INT_MAX && 65536LL * 65537 / 2 > INT_MAX);
    // XOR: 1 ^ 2 ^ ... ^ 6 = 7 e, sem o 5, 2 (7 ^ 2 = 5)
    int a = 0, b = 0;
    for (int i = 1; i <= 6; i++) a ^= i;
    for (int x : {3, 6, 1, 2, 4}) b ^= x;
    assert(a == 7 && b == 2 && (a ^ b) == 5);
}
