// Compara com um set de somas (força bruta sobre subconjuntos).
#include "scripts/teste_solucao.hpp"
#include "cses-1745.cpp"
#undef main

int main() {
    assert(roda("4\n4 2 5 2\n") == "9\n2 4 5 6 7 8 9 11 13\n");
    mt19937 rng(1745);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 10 + 1;
        vi a(n);
        string in = to_string(n) + "\n";
        for (int& x : a) x = rng() % 1000 + 1, in += to_string(x) + " ";
        set<int> s;
        for (int m = 1; m < (1 << n); m++) {
            int x = 0;
            for (int i = 0; i < n; i++) if (m >> i & 1) x += a[i];
            s.insert(x);
        }
        string esp = to_string(s.size()) + "\n";
        bool p = true;
        for (int x : s) esp += (p ? "" : " ") + to_string(x), p = false;
        assert(roda(in + "\n") == esp + "\n");
    }
}
