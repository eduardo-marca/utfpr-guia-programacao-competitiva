// Problema C: contra uma busca em todos os caminhos simples.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int n, melhor;
int a[5][5];
bool comida[5][5];

void tenta(int i, int j, int ordem) {
    if (i == n - 1 && j == n - 1) {
        if (melhor == -1 || ordem < melhor) melhor = ordem;
        return;
    }
    comida[i][j] = true;
    for (auto [x, y] : {pair{i + 1, j}, {i - 1, j}, {i, j + 1}, {i, j - 1}}) {
        if (x < 0 || y < 0 || x >= n || y >= n || comida[x][y]) continue;
        bool par = (ordem + 1) % 2 == 0;
        if (par ? a[x][y] < a[i][j] : a[x][y] > a[i][j]) tenta(x, y, ordem + 1);
    }
    comida[i][j] = false;
}

int main() {
    mt19937 rng(1);
    int possiveis = 0, voltas = 0;
    for (int caso = 0; caso < 100000; caso++) {
        n = caso < 20 ? 1 : rng() % 4 + 2;
        int valores = rng() % 9 + 2;
        string e = to_string(n) + "\n";
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                a[i][j] = rng() % valores + 1;
                // Metade dos casos com alternância, para haver caminhos.
                if (caso % 2 && (i + j) % 2 == 0) a[i][j] += valores / 2;
                e += to_string(a[i][j]) + (j == n - 1 ? "\n" : " ");
            }
        melhor = -1;
        tenta(0, 0, 1);
        possiveis += melhor != -1;
        voltas += melhor > 2 * n - 1;
        assert(roda(e) == to_string(melhor) + "\n");
    }
    // O sorteio precisa exercitar os casos interessantes.
    assert(possiveis > 1000 && voltas > 100);
}
