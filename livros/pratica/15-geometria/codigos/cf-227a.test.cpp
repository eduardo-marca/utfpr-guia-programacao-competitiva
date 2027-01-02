// Confere casos com cada resposta e a convenção do eixo y para cima.
#include "scripts/teste_solucao.hpp"
#include "cf-227a.cpp"
#undef main

int main() {
    assert(roda("0 0\n0 1\n1 1\n") == "RIGHT\n");   // norte, depois leste
    assert(roda("0 0\n0 1\n-1 1\n") == "LEFT\n");   // norte, depois oeste
    assert(roda("-1 -1\n-3 -3\n-4 -4\n") == "TOWARDS\n");
    mt19937 rng(227);
    for (int t = 0; t < 2000; t++) {
        ll v[6];
        for (ll& x : v) x = (ll)(rng() % 11) - 5;
        // ângulo da curva em ponto flutuante, longe de zero
        ld a1 = atan2l(v[3] - v[1], v[2] - v[0]);
        ld a2 = atan2l(v[5] - v[3], v[4] - v[2]);
        if ((v[0] == v[2] && v[1] == v[3]) || (v[2] == v[4] && v[3] == v[5]))
            continue;
        ld d = a2 - a1;
        while (d > M_PI) d -= 2 * M_PI;
        while (d <= -M_PI) d += 2 * M_PI;
        if (fabsl(d) < 1e-9 || fabsl(fabsl(d) - M_PI) < 1e-9) continue;
        string in;
        for (ll x : v) in += to_string(x) + " ";
        assert(roda(in + "\n") == (d > 0 ? "LEFT\n" : "RIGHT\n"));
    }
}
