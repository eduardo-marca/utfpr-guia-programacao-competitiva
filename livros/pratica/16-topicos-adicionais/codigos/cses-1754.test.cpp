// Compara com a DP sobre todos os pares pequenos.
#include "scripts/teste_solucao.hpp"
#include "cses-1754.cpp"
#undef main

int main() {
    const int N = 60;
    vector<vector<bool>> ok(N + 1, vector<bool>(N + 1, false));
    ok[0][0] = true;
    for (int a = 0; a <= N; a++)
        for (int b = 0; b <= N; b++) {
            if (a >= 1 && b >= 2 && ok[a - 1][b - 2]) ok[a][b] = true;
            if (a >= 2 && b >= 1 && ok[a - 2][b - 1]) ok[a][b] = true;
        }
    string in, esp;
    int c = 0;
    for (int a = 0; a <= N; a++)
        for (int b = 0; b <= N; b++) {
            in += to_string(a) + " " + to_string(b) + "\n", c++;
            esp += ok[a][b] ? "YES\n" : "NO\n";
        }
    assert(roda(to_string(c) + "\n" + in) == esp);
    // texto: (2, 1) e (3, 3) sim; (2, 2) não; (1, 5) não (5 > 2 * 1)
    assert(ok[2][1] && ok[3][3] && !ok[2][2] && !ok[1][5]);
}
