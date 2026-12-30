// Problema B: todas as strings com N <= 12, contra o teste de cada trecho.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    for (int n = 1; n <= 12; n++)
        for (int e = 0; e < 1 << n; e++) {
            string s;
            for (int i = 0; i < n; i++) s += e >> i & 1 ? 'R' : 'S';
            int melhor = 0;
            for (int k = 1; k <= n; k++)
                if (s.find(string(k, 'R')) != string::npos) melhor = k;
            assert(roda(to_string(n) + "\n" + s + "\n") ==
                   to_string(melhor) + "\n");
        }
}
