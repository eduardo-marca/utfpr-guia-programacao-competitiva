// Compara com a simulação direta.
#include "scripts/teste_solucao.hpp"
#include "cses-1651.cpp"
#undef main

int main() {
    assert(roda("8 3\n3 2 4 5 1 1 5 3\n2 4\n1 2 5 1\n2 4\n") == "5\n6\n");
    mt19937 rng(1651);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 7 + 1, q = rng() % 8 + 1;
        vll x(n);
        string in = to_string(n) + " " + to_string(q) + "\n", esp;
        for (ll& v : x) v = rng() % 10 + 1, in += to_string(v) + " ";
        in += "\n";
        while (q--) {
            if (rng() % 2) {
                int a = rng() % n, b = rng() % n;
                if (a > b) swap(a, b);
                ll u = rng() % 1000000000 + 1;
                in += "1 " + to_string(a + 1) + " " + to_string(b + 1) + " " +
                      to_string(u) + "\n";
                for (int i = a; i <= b; i++) x[i] += u;
            } else {
                int k = rng() % n;
                in += "2 " + to_string(k + 1) + "\n";
                esp += to_string(x[k]) + "\n";
            }
        }
        assert(roda(in) == esp);
    }
}
