// Problema C: todas as faixas com W <= 6, contra a enumeração de todos os
// conjuntos de seções; depois, W máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    for (int w = 1; w <= 6; w++) {
        // Bit j: seção (1, j); bit w + j: seção (2, j).
        const int total = 1 << (2 * w), linha = (1 << w) - 1;
        vector<int> validos;  // conjuntos sem seções vizinhas
        for (int m = 0; m < total; m++) {
            int c = m & linha, b = m >> w;
            if (!(c & b) && !(c & c >> 1) && !(b & b >> 1))
                validos.push_back(m);
        }
        for (int livres = 0; livres < total; livres++) {
            int certo = 0;
            for (int m : validos)
                if ((m & ~livres) == 0)
                    certo = max(certo, __builtin_popcount(m));
            string e = to_string(w) + "\n";
            for (int i = 0; i < 2 * w; i++) {
                e += livres >> i & 1 ? '.' : '#';
                if (i % w == w - 1) e += "\n";
            }
            assert(roda(e) == to_string(certo) + "\n");
        }
    }
    int w = 200000;
    string livre(w, '.'), metal(w, '#');
    string p = to_string(w) + "\n";
    assert(roda(p + livre + "\n" + livre + "\n") == "200000\n");
    assert(roda(p + livre + "\n" + metal + "\n") == "100000\n");
    assert(roda(p + metal + "\n" + metal + "\n") == "0\n");
}
