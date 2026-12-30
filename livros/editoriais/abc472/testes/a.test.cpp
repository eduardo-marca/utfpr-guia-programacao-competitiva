// Problema A: todas as strings de tamanho até 6 sobre {A, B, Z}, e as de
// tamanho 100 com um único A.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int n = 1, total = 3; n <= 6; n++, total *= 3)
        for (int e = 0; e < total; e++) {
            string s, esperado;
            for (int i = 0, x = e; i < n; i++, x /= 3) {
                s += "ABZ"[x % 3];
                esperado += x % 3 == 0 ? 'A' : '.';
            }
            assert(roda(s + "\n") == esperado + "\n");
        }
    for (int i = 0; i < 100; i++) {
        string s(100, 'Q'), esperado(100, '.');
        s[i] = esperado[i] = 'A';
        assert(roda(s + "\n") == esperado + "\n");
    }
}
