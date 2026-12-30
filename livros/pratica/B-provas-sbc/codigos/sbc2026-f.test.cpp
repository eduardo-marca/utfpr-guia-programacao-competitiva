// Confere as duas leis para todo n até 10^5.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-f.cpp"
#undef main

int main() {
    const int N = 100000;
    vi f(3 * N + 1);
    for (int n = 1; n <= 3 * N; n++) f[n] = stoi(roda(to_string(n) + "\n"));
    for (int n = 1; n < 3 * N; n++) assert(f[n] < f[n + 1]);
    for (int n = 1; n <= N; n++) assert(f[f[n]] == 3 * n);
    assert(f[1] == 2 && f[2] == 3 && f[13] == 22);
    // tabela do texto
    vi t = {2, 3, 6, 7, 8, 9, 12, 15, 18, 19};
    for (int n = 1; n <= 10; n++) assert(f[n] == t[n - 1]);
}
