// Problema F: casos aleatórios pequenos contra todos os subconjuntos, e
// casos médios contra uma mochila separada para cada j.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 23000; caso++) {
        bool pequeno = caso < 20000;
        int n = 1 + rng() % (pequeno ? 7 : 25);
        int m = 1 + rng() % (pequeno ? 12 : 80);
        int menor = 1 + rng() % m;  // às vezes, só preços altos
        vector<int> c(n), v(n);
        string ent = to_string(n) + " " + to_string(m) + "\n", esperado;
        for (int i = 0; i < n; i++) {
            c[i] = menor + rng() % (m - menor + 1);
            v[i] = 1 + rng() % (caso % 2 ? 1000000000 : 10);
            ent += to_string(c[i]) + " " + to_string(v[i]) + "\n";
        }
        for (int j = 0; j <= m; j++) {
            long long melhor = 0;
            if (pequeno) {
                for (int e = 0; e < 1 << n; e++) {
                    long long preco = 0, valor = 0;
                    for (int i = 0; i < n; i++)
                        if (e >> i & 1) preco += max(0, c[i] - j), valor += v[i];
                    if (preco <= m) melhor = max(melhor, valor);
                }
            } else {
                vector<long long> dp(m + 1, 0);
                for (int i = 0; i < n; i++) {
                    int p = max(0, c[i] - j);
                    for (int s = m; s >= p; s--)
                        dp[s] = max(dp[s], dp[s - p] + v[i]);
                }
                melhor = dp[m];
            }
            esperado += to_string(melhor) + "\n";
        }
        assert(roda(ent) == esperado);
    }
}
