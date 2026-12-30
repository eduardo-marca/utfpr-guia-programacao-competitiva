// Problema A: todas as entradas com letras de A a D, contra o teste
// direto das quatro escolhas possíveis.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    auto letra = [](int m, int i) { return char('A' + (m >> (2 * i) & 3)); };
    for (int m = 0; m < 1 << 12; m++) {
        string s{letra(m, 0), letra(m, 1)}, t{letra(m, 2), letra(m, 3)},
            u{letra(m, 4), letra(m, 5)};
        bool ok = false;
        for (char x : s)
            for (char y : t) ok |= (string{x, y} == u);
        assert(roda(s + "\n" + t + "\n" + u + "\n") == (ok ? "Yes\n" : "No\n"));
    }
}
