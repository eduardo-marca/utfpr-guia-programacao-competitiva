// Compara com a contagem direta dos divisores.
#include "scripts/teste_solucao.hpp"
#include "cses-1713.cpp"
#undef main

int main() {
    assert(roda("3\n16\n17\n18\n") == "5\n2\n6\n");
    mt19937 rng(1713);
    string in = "300\n", esp;
    for (int i = 0; i < 300; i++) {
        int x = i < 100 ? i + 1 : rng() % 1000000 + 1;
        if (i == 100) x = 720720;
        if (i == 101) x = 1000000;
        in += to_string(x) + "\n";
        int c = 0;
        for (int d = 1; (ll)d * d <= x; d++)
            if (x % d == 0) c += (d * d == x ? 1 : 2);
        esp += to_string(c) + "\n";
    }
    assert(roda(in) == esp);
    // texto: 720720 tem 240 divisores; o máximo até 1e6 é 240
    assert(roda("2\n720720\n1000000\n") == "240\n49\n");
}
