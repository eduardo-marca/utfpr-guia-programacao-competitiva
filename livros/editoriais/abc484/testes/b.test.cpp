// Problema B: todos os conjuntos de bolas, em 10 ordens cada um.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int m = 1; m < 512; m++)  // bit i: a bola i + 1 está na mesa
        for (int vez = 0; vez < 10; vez++) {
            vector<int> bolas;
            for (int i = 0; i < 9; i++)
                if (m >> i & 1) bolas.push_back(i + 1);
            int certo = m >> 8 & 1 ? bolas[0] : -1;
            shuffle(bolas.begin(), bolas.end(), rng);
            string e = to_string(bolas.size()) + "\n";
            for (int b : bolas) e += to_string(b) + " ";
            assert(roda(e + "\n") == to_string(certo) + "\n");
        }
}
