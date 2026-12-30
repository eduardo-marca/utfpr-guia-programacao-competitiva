// Problema E: contra a divisão, dígito a dígito, dos números 9, 99, 999...
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    // Com A, B <= 60 as ordens são menores que 60. Se há algum n válido,
    // há pelo menos um a cada dois múltiplos de ordem(A): os 8 primeiros
    // ficam abaixo de 16 * 60 = 960.
    const int LIM = 1000;
    for (int a = 2; a <= 60; a++)
        for (int b = 2; b <= 60; b++) {
            vector<long long> validos;
            long long ra = 0, rb = 0, rm = 0;
            for (int n = 1; n <= LIM; n++) {
                ra = (ra * 10 + 9) % a;
                rb = (rb * 10 + 9) % b;
                rm = (rm * 10 + 9) % MOD;
                if (ra == 0 && rb != 0) validos.push_back(rm);
            }
            for (int k = 1; k <= 8; k++) {
                long long resp = validos.empty() ? -1 : validos.at(k - 1);
                string e = to_string(a) + " " + to_string(b) + " " +
                           to_string(k) + "\n";
                assert(roda(e) == to_string(resp) + "\n");
            }
        }
    // Citados no editorial.
    assert(ordem(11) == 2 && ordem(37) == 3);
}
