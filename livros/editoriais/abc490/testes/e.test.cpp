// Problema E: contra uma busca exata em todas as configurações das pilhas
// (todos os vetores com N <= 5 e A <= 3); depois, valores máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    for (int n = 1; n <= 5; n++) {
        int total = 1;
        vector<int> pot;
        for (int i = 0; i < n; i++) pot.push_back(total), total *= 4;
        for (int k = 1; k <= n; k++) {
            // minimo[v]: compras para zerar a configuração v (na base 4).
            // Uma compra sempre leva a um código menor.
            vector<int> minimo(total, 0);
            for (int v = 1; v < total; v++) {
                minimo[v] = INT_MAX;
                for (int l = 0; l < n; l++) {
                    int resto = v;
                    for (int r = l; r < min(n, l + k); r++) {
                        if (v / pot[r] % 4 == 0) break;
                        resto -= pot[r];
                        minimo[v] = min(minimo[v], minimo[resto] + 1);
                    }
                }
                string e = to_string(n) + " " + to_string(k) + "\n";
                for (int i = 0; i < n; i++)
                    e += to_string(v / pot[i] % 4) + " ";
                assert(roda(e) == to_string(minimo[v]) + "\n");
            }
        }
    }

    // N máximo, todos iguais a 10^9: a resposta é 10^9 * ceil(N / K).
    int n = 200000;
    string v;
    for (int i = 0; i < n; i++) v += " 1000000000";
    for (int k : {1, 7, 1000, n}) {
        long long certo = 1000000000LL * ((n + k - 1) / k);
        assert(roda(to_string(n) + " " + to_string(k) + "\n" + v) ==
               to_string(certo) + "\n");
    }
}
