// Problema F: casos aleatórios com N <= 9 contra a soma direta sobre todos os
// pares de casas; e N = 1500 com o mesmo número de pessoas em cada casa, em
// que a soma é feita por anéis.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

string resolve(long long m, const vector<long long>& a,
               const vector<long long>& b) {
    string ent = to_string(a.size()) + " " + to_string(m) + "\n";
    for (auto v : a) ent += to_string(v) + " ";
    ent += "\n";
    for (auto v : b) ent += to_string(v) + " ";
    return roda(ent + "\n");
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = 1 + rng() % 9;
        long long m = 2 + rng() % (caso % 2 ? 30 : 1999999);
        vector<long long> a(n), b(n);
        for (auto& v : a) v = 1 + rng() % (m - 1);
        for (auto& v : b) v = 1 + rng() % (m - 1);
        long long esperado = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                long long f = 0;
                for (int s = 0; s < n; s++)
                    for (int t = 0; t < n; t++)
                        f += a[s] * b[t] % m * max(abs(s - i), abs(t - j));
                esperado ^= f + (long long)i * n + j;
            }
        assert(resolve(m, a, b) == to_string(esperado) + "\n");
    }

    // A = 1 e B = M - 1: toda casa tem M - 1 pessoas. As casas a distância
    // maior que d do ponto (i, j) são as de fora de um quadrado.
    const int n = 1500;
    const long long m = 2000000;
    long long esperado = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            long long soma = 0;
            for (int d = 0; d < n; d++) {
                long long lin = min(n - 1, i + d) - max(0, i - d) + 1;
                long long col = min(n - 1, j + d) - max(0, j - d) + 1;
                if (lin * col == (long long)n * n) break;
                soma += (long long)n * n - lin * col;
            }
            esperado ^= soma * (m - 1) + (long long)i * n + j;
        }
    assert(resolve(m, vector<long long>(n, 1), vector<long long>(n, m - 1)) ==
           to_string(esperado) + "\n");
}
