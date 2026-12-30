// Compara com o triângulo de Pascal.
#include "scripts/teste_solucao.hpp"
#include "cses-1079.cpp"
#undef main

int main() {
    assert(roda("3\n5 3\n8 1\n9 5\n") == "10\n8\n126\n");
    vector<vll> pas(200, vll(200, 0));
    for (int i = 0; i < 200; i++) {
        pas[i][0] = 1;
        for (int j = 1; j <= i; j++) pas[i][j] = (pas[i - 1][j - 1] + pas[i - 1][j]) % P;
    }
    string in, esp;
    int c = 0;
    for (int a = 0; a < 200; a += 7)
        for (int b = 0; b <= a; b += 3) {
            in += to_string(a) + " " + to_string(b) + "\n";
            esp += to_string(pas[a][b]) + "\n", c++;
        }
    assert(roda(to_string(c) + "\n" + in) == esp);
}
