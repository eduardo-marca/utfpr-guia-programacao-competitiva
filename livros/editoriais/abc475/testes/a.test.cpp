// Problema A: strings aleatórias de todos os tamanhos. Nas posições pares
// da saída fica S, e nas ímpares, só a letra o.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        string s(2 + rng() % 9, 'a');
        for (char& c : s) c = char('a' + rng() % 26);
        string r = roda(s + "\n");
        assert(r.size() == 2 * s.size() && r.back() == '\n');
        for (size_t i = 0; i + 1 < r.size(); i++)
            assert(r[i] == (i % 2 == 0 ? s[i / 2] : 'o'));
    }
}
