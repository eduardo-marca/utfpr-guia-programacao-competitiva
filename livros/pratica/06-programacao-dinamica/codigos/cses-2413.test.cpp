// Compara com a força bruta: cobre a grade 2 x n com retângulos de todos
// os jeitos (sempre pela primeira célula vazia) e conta.
#include "scripts/teste_solucao.hpp"
#include "cses-2413.cpp"
#undef main

int conta(vector<array<bool, 2>>& g, int n) {
    int i = 0, c = 0;
    while (i < n && g[i][c]) c == 0 ? c = 1 : (c = 0, i++);
    if (i == n) return 1;               // tudo coberto
    int total = 0;
    for (int w = 1; w <= 2 - c; w++)    // largura do bloco
        for (int h = 1; i + h <= n; h++) {
            bool livre = true;
            for (int y = i; y < i + h; y++)
                for (int x = c; x < c + w; x++) livre &= !g[y][x];
            if (!livre) break;
            for (int y = i; y < i + h; y++)
                for (int x = c; x < c + w; x++) g[y][x] = true;
            total += conta(g, n);
            for (int y = i; y < i + h; y++)
                for (int x = c; x < c + w; x++) g[y][x] = false;
        }
    return total;
}

int main() {
    string e = "8\n", esperado;
    for (int n = 1; n <= 8; n++) {
        vector<array<bool, 2>> g(n, {false, false});
        e += to_string(n) + "\n";
        esperado += to_string(conta(g, n)) + "\n";
    }
    assert(roda(e) == esperado);
}
