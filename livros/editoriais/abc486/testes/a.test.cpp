// Problema A: todas as strings de até 6 letras, desfazendo a tradução.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int n = 1, total = 3; n <= 6; n++, total *= 3)
        for (int x = 0; x < total; x++) {
            string s;
            for (int i = 0, y = x; i < n; i++, y /= 3) s += char('A' + y % 3);
            istringstream saida(roda(to_string(n) + "\n" + s + "\n"));
            string palavra, volta;
            while (saida >> palavra) {
                assert(palavra == "Alpha" || palavra == "Bravo" ||
                       palavra == "Charlie");
                volta += palavra[0];
            }
            assert(volta == s);
        }
}
