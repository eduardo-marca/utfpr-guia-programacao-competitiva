// Contra todas as sequências.
#include "scripts/teste_solucao.hpp"
#include "final2025-b.cpp"
#undef main

int main() {
    for (int k = 1; k <= 5; k++)
        for (int n = 1; n <= 8; n++) {
            function<int(int, int)> f = [&](int i, int s) {
                if (i > n) return 1;
                int r = 0;
                for (int x = 1; x <= k; x++)
                    if ((s + x) % i == 0) r += f(i + 1, s + x);
                return r;
            };
            assert(roda(to_string(n) + " " + to_string(k)) ==
                   to_string(f(1, 0)) + "\n");
        }
}
