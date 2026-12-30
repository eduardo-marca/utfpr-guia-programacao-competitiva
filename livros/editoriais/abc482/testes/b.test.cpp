// Problema B: contra a busca do menor conjunto de células que, marcado,
// completa alguma reta.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

bool bingo(int m) {
    int d1 = 0, d2 = 0;
    for (int i = 0; i < 5; i++) {
        int lin = 0, col = 0;
        for (int j = 0; j < 5; j++) {
            lin += m >> (5 * i + j) & 1;
            col += m >> (5 * j + i) & 1;
        }
        if (lin == 5 || col == 5) return true;
        d1 += m >> (5 * i + i) & 1;
        d2 += m >> (5 * i + 4 - i) & 1;
    }
    return d1 == 5 || d2 == 5;
}

// Dá para completar uma reta marcando k células de número >= ini?
bool consegue(int m, int k, int ini) {
    if (bingo(m)) return true;
    if (k == 0) return false;
    for (int c = ini; c < 25; c++)
        if (!(m >> c & 1) && consegue(m | 1 << c, k - 1, c + 1)) return true;
    return false;
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int m = 0, dens = rng() % 11;
        string e;
        for (int c = 0; c < 25; c++) {
            bool o = (int)(rng() % 10) < dens;
            m |= o << c;
            e += o ? 'o' : '.';
            if (c % 5 == 4) e += '\n';
        }
        int k = 0;
        while (!consegue(m, k, 0)) k++;
        assert(roda(e) == to_string(k) + "\n");
    }
}
