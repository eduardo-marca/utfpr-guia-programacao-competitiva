// Problema C: há várias respostas, então conferimos a condição m >= 2k para
// todo n até 3000 e para valores grandes, inclusive o máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

void confere(const vector<int>& ns) {
    string e = to_string(ns.size()) + "\n";
    for (int n : ns) e += to_string(n) + "\n";
    istringstream saida(roda(e));
    for (int n : ns) {
        int k = 0, m = 0;
        for (int i = 1; i <= n; i++) {
            int d;
            assert(saida >> d && (d == 0 || d == 1));
            k |= i;
            m ^= i << d;
        }
        assert(m >= 2 * k);
    }
    string resto;
    assert(!(saida >> resto));
}

int main() {
    vector<int> ns(3000);
    iota(ns.begin(), ns.end(), 1);
    confere(ns);
    confere({3, 6, 9, 5, 11});
    for (int n : {65535, 65536, 131071, 131072, 131073, 199999, 200000})
        confere({n});
}
