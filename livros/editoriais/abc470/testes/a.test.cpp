// Problema A: todas as entradas válidas, contra uma lista em que os
// múltiplos de 3 são marcados de três em três, sem usar divisão.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int n = 1; n <= 100; n++) {
        vector<string> linha(n + 1);
        for (int i = 1; i <= n; i++) linha[i] = to_string(i);
        for (int i = 3; i <= n; i += 3) linha[i] = "Fizz";
        string esperado;
        for (int i = 1; i <= n; i++) esperado += linha[i] + "\n";
        assert(roda(to_string(n) + "\n") == esperado);
    }
}
