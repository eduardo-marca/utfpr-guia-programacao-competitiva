// Compara com a simulação direta O(nq).
#include "scripts/teste_solucao.hpp"
#include "cses-1144.cpp"
#undef main

int main() {
    assert(roda("5 3\n3 7 2 2 5\n? 2 3\n! 3 6\n? 2 3\n") == "3\n2\n");
    mt19937 rng(1144);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 6 + 1, q = rng() % 8 + 1;
        vi p(n);
        string in = to_string(n) + " " + to_string(q) + "\n", esp;
        for (int& x : p) x = rng() % 10 + 1, in += to_string(x) + " ";
        in += "\n";
        while (q--) {
            if (rng() % 2) {
                int k = rng() % n, x = rng() % 10 + 1;
                in += "! " + to_string(k + 1) + " " + to_string(x) + "\n";
                p[k] = x;
            } else {
                int a = rng() % 12 + 1, b = a + rng() % 5;
                in += "? " + to_string(a) + " " + to_string(b) + "\n";
                int c = 0;
                for (int x : p) c += (a <= x && x <= b);
                esp += to_string(c) + "\n";
            }
        }
        assert(roda(in) == esp);
    }
}
