// Verificador: os dois conjuntos particionam 1..n e têm a mesma soma;
// NO só quando a soma total é ímpar.
#include "scripts/teste_solucao.hpp"
#include "cses-1092.cpp"
#undef main

int main() {
    assert(roda("6\n") == "NO\n");
    for (int n = 1; n <= 300; n++) {
        string out = roda(to_string(n) + "\n");
        ll total = (ll)n * (n + 1) / 2;
        if (total % 2) { assert(out == "NO\n"); continue; }
        istringstream in(out);
        string yes;
        in >> yes;
        assert(yes == "YES");
        vector<bool> visto(n + 1, false);
        ll soma[2] = {0, 0};
        for (int c = 0; c < 2; c++) {
            int k;
            in >> k;
            assert(k >= 1);
            while (k--) {
                int x;
                in >> x;
                assert(x >= 1 && x <= n && !visto[x]);
                visto[x] = true, soma[c] += x;
            }
        }
        assert(soma[0] == soma[1]);
        for (int x = 1; x <= n; x++) assert(visto[x]);
    }
}
