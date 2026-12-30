// Confere a saída para todo n até 2000, compara a existência com uma
// força bruta (todas as permutações) para n <= 8 e confere a ideia
// errada do texto (ímpares antes dos pares).
#include "scripts/teste_solucao.hpp"
#include "cses-1070.cpp"
#undef main

bool valida(const vi& p) {
    for (int i = 0; i + 1 < sz(p); i++)
        if (abs(p[i] - p[i + 1]) == 1) return false;
    return true;
}

int main() {
    for (int n = 1; n <= 8; n++) {
        vi p(n);
        iota(all(p), 1);
        bool existe = false;
        do existe |= valida(p);
        while (next_permutation(all(p)));
        assert(existe == !(n == 2 || n == 3));
    }
    for (int n = 1; n <= 2000; n++) {
        string s = roda(to_string(n) + "\n");
        if (n == 2 || n == 3) { assert(s == "NO SOLUTION\n"); continue; }
        istringstream in(s);
        vi p;
        int x;
        while (in >> x) p.push_back(x);
        vi q = p;
        sort(all(q));
        for (int i = 0; i < n; i++) assert(q[i] == i + 1);
        assert(valida(p));
    }
    // ímpares antes dos pares: falha só em n = 4 (1 3 2 4) entre n >= 4
    for (int n = 4; n <= 50; n++) {
        vi p;
        for (int i = 1; i <= n; i += 2) p.push_back(i);
        for (int i = 2; i <= n; i += 2) p.push_back(i);
        assert(valida(p) == (n != 4));
    }
    assert(roda("6\n") == "2 4 6 1 3 5 \n");
}
