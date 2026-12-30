// Problema A: todas as strings de tamanho 1 a 10.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    int casos = 0;
    for (int n = 1; n <= 10; n++)
        for (int m = 0; m < 1 << n; m++, casos++) {
            string s;
            bool impar = false;
            for (int i = 0; i < n; i++) {
                bool o = m >> i & 1;
                s += o ? 'o' : '.';
                impar ^= o;
            }
            assert(roda(s + "\n") == (impar ? "odd\n" : "even\n"));
        }
    assert(casos == 2046);  // citado no editorial
}
