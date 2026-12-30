// Contra a simulação, com todas as cadeias até 12 lâmpadas.
#include "scripts/teste_solucao.hpp"
#include "final2026-d.cpp"
#undef main

int main() {
    for (int n = 1; n <= 12; n++)
        for (int m = 0; m < 1 << n; m++) {
            string s;
            for (int i = 0; i < n; i++) s += '0' + (m >> i & 1);
            int x = m, a = n, b = 0;
            for (int i = 0; i < n; i++) {
                x ^= ((1 << n) - 1) ^ (1 << i);
                a = min(a, __builtin_popcount(x));
                b = max(b, __builtin_popcount(x));
            }
            assert(roda(s) == to_string(a) + " " + to_string(b) + "\n");
        }
}
