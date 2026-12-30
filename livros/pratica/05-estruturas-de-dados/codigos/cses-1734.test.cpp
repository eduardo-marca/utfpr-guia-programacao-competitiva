// Compara com a força bruta (set em cada intervalo).
#include "scripts/teste_solucao.hpp"
#include "cses-1734.cpp"
#undef main

int main() {
    assert(roda("5 3\n3 2 3 1 2\n1 3\n2 4\n1 5\n") == "2\n3\n3\n");
    mt19937 rng(1734);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 8 + 1, q = rng() % 8 + 1;
        vi x(n);
        string in = to_string(n) + " " + to_string(q) + "\n", esp;
        for (int& v : x) v = rng() % 4 + 1, in += to_string(v) + " ";
        in += "\n";
        while (q--) {
            int a = rng() % n, b = rng() % n;
            if (a > b) swap(a, b);
            in += to_string(a + 1) + " " + to_string(b + 1) + "\n";
            esp += to_string(sz(set<int>(x.begin() + a, x.begin() + b + 1))) +
                   "\n";
        }
        assert(roda(in) == esp);
    }
}
