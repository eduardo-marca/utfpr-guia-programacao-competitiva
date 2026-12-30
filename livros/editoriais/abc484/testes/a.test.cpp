// Problema A: todas as entradas, contra a marcação dos pedaços retirados.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int b = 1; b <= 29; b++)
        for (int r = 1; r <= 29; r++) {
            vector<vector<int>> barra(30, vector<int>(30, 1));
            for (int i = 0; i < b; i++)
                for (int& c : barra[29 - i]) c = 0;
            for (int j = 0; j < r; j++)
                for (auto& linha : barra) linha[29 - j] = 0;
            int certo = 0;
            for (auto& linha : barra)
                for (int c : linha) certo += c;
            assert(roda(to_string(b) + " " + to_string(r) + "\n") ==
                   to_string(certo) + "\n");
        }
}
