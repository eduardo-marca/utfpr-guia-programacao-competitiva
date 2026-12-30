// Compara com a DP sem a simetria (cortes em todas as posições) e
// confere que o guloso de Euclides não é ótimo em 5 x 6.
#include "scripts/teste_solucao.hpp"
#include "cses-1744.cpp"
#undef main

int main() {
    const int N = 14;
    vector<vi> d(N + 1, vi(N + 1, INT_MAX));
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++) {
            if (i == j) d[i][j] = 0;
            for (int k = 1; k < i; k++)
                d[i][j] = min(d[i][j], d[k][j] + d[i - k][j] + 1);
            for (int k = 1; k < j; k++)
                d[i][j] = min(d[i][j], d[i][k] + d[i][j - k] + 1);
        }
    for (int a = 1; a <= N; a++)
        for (int b = 1; b <= N; b++)
            assert(roda(to_string(a) + " " + to_string(b) + "\n") ==
                   to_string(d[a][b]) + "\n");
    assert(roda("5 6\n") == "4\n");     // o guloso usaria 5 cortes
}
