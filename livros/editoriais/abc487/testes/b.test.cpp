// Problema B: todas as 10^4 entradas, contra a soma com inteiros (tudo
// multiplicado por 2^40) de até 41 fatias.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    int maior = 0;
    for (long long a = 1; a <= 100; a++)
        for (long long b = 1; b <= 100; b++) {
            long long soma = 0;
            int resp = -1;
            for (int k = 1; k <= 41 && resp == -1; k++) {
                soma += (a << 40) >> (k - 1);
                if (soma >= b << 40) resp = k;
            }
            maior = max(maior, resp);
            assert(roda(to_string(a) + " " + to_string(b) + "\n") ==
                   to_string(resp) + "\n");
        }
    assert(maior == 7);  // citado no editorial
}
