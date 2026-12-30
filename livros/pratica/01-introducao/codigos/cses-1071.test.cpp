// Compara com a espiral construída célula a célula (10 x 10) e confere
// o canto do maior caso.
#include "scripts/teste_solucao.hpp"
#include "cses-1071.cpp"
#undef main

int main() {
    const int N = 10;
    vector<vll> g(N + 1, vll(N + 1, 0));
    ll v = 1;
    for (int z = 1; z <= N; z++) {   // monta a camada z
        vector<pii> cel;
        for (int y = 1; y <= z; y++) cel.push_back({y, z});      // desce
        for (int x = z - 1; x >= 1; x--) cel.push_back({z, x});  // esquerda
        if (z % 2 == 1) reverse(all(cel));
        for (auto [y, x] : cel) g[y][x] = v++;
    }
    // a parte de cima à esquerda, como no enunciado
    assert((g[1][1] == 1 && g[1][2] == 2 && g[2][2] == 3 && g[2][1] == 4 &&
            g[3][1] == 5 && g[1][3] == 9 && g[4][1] == 16 && g[1][5] == 25));
    string in = to_string(N * N) + "\n", esp;
    for (int y = 1; y <= N; y++)
        for (int x = 1; x <= N; x++)
            in += to_string(y) + " " + to_string(x) + "\n",
            esp += to_string(g[y][x]) + "\n";
    assert(roda(in) == esp);
    // exemplo do texto: (3, 2) -> 6, (2, 5) -> 24, (5, 5) -> 21
    assert(g[3][2] == 6 && g[2][5] == 24 && g[5][5] == 21);
    // (1e9, 1e9): camada par, x == z: (z-1)^2 + z = z^2 - z + 1
    assert(roda("1\n1000000000 1000000000\n") == "999999999000000001\n");
}
