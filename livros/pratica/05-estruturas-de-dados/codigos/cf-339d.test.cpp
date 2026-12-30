// Compara com a simulação literal do enunciado (reduz o vetor inteiro).
#include "scripts/teste_solucao.hpp"
#include "cf-339d.cpp"
#undef main

int literal(vi a) {
    for (int h = 1; sz(a) > 1; h++) {
        vi b;
        for (int i = 0; i < sz(a); i += 2)
            b.push_back(h % 2 ? a[i] | a[i + 1] : a[i] ^ a[i + 1]);
        a = b;
    }
    return a[0];
}

int main() {
    // exemplo do texto
    assert(literal({1, 6, 3, 5}) == 0 && literal({4, 6, 3, 5}) == 1);
    assert(roda("2 3\n1 6 3 5\n1 4\n3 4\n2 1\n") == "1\n3\n0\n");
    mt19937 rng(339);
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 5 + 1, m = rng() % 6 + 1, N = 1 << n;
        vi a(N);
        string in = to_string(n) + " " + to_string(m) + "\n", esp;
        for (int& x : a) x = rng() % 64, in += to_string(x) + " ";
        in += "\n";
        while (m--) {
            int p = rng() % N, b = rng() % 64;
            in += to_string(p + 1) + " " + to_string(b) + "\n";
            a[p] = b, esp += to_string(literal(a)) + "\n";
        }
        assert(roda(in) == esp);
    }
}
