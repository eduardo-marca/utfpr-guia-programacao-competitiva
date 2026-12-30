// Compara com a DP de distribuição (criança por criança).
#include "scripts/teste_solucao.hpp"
#include "cses-1716.cpp"
#undef main

int main() {
    assert(roda("3 2\n") == "6\n");
    for (int n = 1; n <= 8; n++)
        for (int m = 1; m <= 8; m++) {
            vll f(m + 1, 0);        // f[s]: maneiras de somar s até aqui
            f[0] = 1;
            for (int i = 0; i < n; i++)
                for (int s = 1; s <= m; s++) f[s] += f[s - 1];
            string in = to_string(n) + " " + to_string(m) + "\n";
            assert(roda(in) == to_string(f[m] % P) + "\n");
        }
    // exemplo do texto: 4 crianças, 3 maçãs -> C(6, 3) = 20
    assert(roda("4 3\n") == "20\n");
}
