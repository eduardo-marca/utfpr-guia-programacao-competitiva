// Compara com a DP das posições para n até 3000.
#include "scripts/teste_solucao.hpp"
#include "cf-1537d.cpp"
#undef main

int main() {
    int N = 3000;
    vector<bool> vence(N + 1, false);
    for (int x = 2; x <= N; x++)
        for (int d = 2; d < x && !vence[x]; d++)
            if (x % d == 0 && !vence[x - d]) vence[x] = true;
    string in, esp;
    for (int x = 1; x <= N; x++)
        in += to_string(x) + "\n", esp += vence[x] ? "Alice\n" : "Bob\n";
    assert(roda(to_string(N) + "\n" + in) == esp);
    // texto: 8 = 2^3 perde, 16 = 2^4 ganha
    assert(!vence[8] && vence[16] && !vence[2] && vence[4]);
}
