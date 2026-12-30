// Problema F: contra uma BFS em todos os estados das luzes. Todas as
// diferenças com N <= 5 e todo K; com N = 6, uma amostra.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int n = 1; n <= 6; n++) {
        for (int k = 1; k <= n; k++) {
            // dist[e]: operações para avançar cada luz i de (e >> 3i) & 7.
            const int total = 1 << (3 * n);
            vector<int> dist(total, -1), fila{0};
            dist[0] = 0;
            for (size_t q = 0; q < fila.size(); q++) {
                int e = fila[q];
                for (int i = 0; i < n; i++) {
                    int f = e;
                    for (int j = i; j < i + k; j++) {
                        int b = 3 * (j % n);
                        int cor = f >> b & 7;
                        f ^= (cor ^ ((cor + 1) % 8)) << b;
                    }
                    if (dist[f] == -1) {
                        dist[f] = dist[e] + 1;
                        fila.push_back(f);
                    }
                }
            }
            for (int e = 0; e < total; e++) {
                if (n == 6 && rng() % 10) continue;
                string a, b;
                for (int i = 0; i < n; i++) {
                    int c = rng() % 8;
                    a += to_string(c + 1) + " ";
                    b += to_string((c + (e >> (3 * i) & 7)) % 8 + 1) + " ";
                }
                string ent = to_string(n) + " " + to_string(k) + "\n";
                assert(roda(ent + a + "\n" + b + "\n") ==
                       to_string(dist[e]) + "\n");
            }
        }
    }
}
