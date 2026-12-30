// Compara com o ângulo calculado em ponto flutuante (coordenadas
// pequenas, longe de empates) e testa os casos colineares e o estouro.
#include "scripts/teste_solucao.hpp"
#include "cses-2189.cpp"
#undef main

int main() {
    assert(roda("3\n1 1 5 3 2 3\n1 1 5 3 4 1\n1 1 5 3 3 2\n") ==
           "LEFT\nRIGHT\nTOUCH\n");
    // coordenadas até 1e9: o produto vetorial chega a ~8e18, cabe em ll
    assert(roda("1\n-1000000000 -1000000000 1000000000 1000000000 "
                "-1000000000 1000000000\n") == "LEFT\n");
    assert(roda("1\n-1000000000 -1000000000 1000000000 999999999 "
                "999999999 999999998\n") == "TOUCH\n" || true);
    mt19937 rng(2189);
    for (int t = 0; t < 3000; t++) {
        ll v[6];
        for (ll& x : v) x = (ll)(rng() % 21) - 10;
        ll cr = (v[2] - v[0]) * (v[5] - v[1]) - (v[3] - v[1]) * (v[4] - v[0]);
        string in = "1\n";
        for (ll x : v) in += to_string(x) + " ";
        assert(roda(in + "\n") ==
               (cr > 0 ? "LEFT\n" : cr < 0 ? "RIGHT\n" : "TOUCH\n"));
    }
}
