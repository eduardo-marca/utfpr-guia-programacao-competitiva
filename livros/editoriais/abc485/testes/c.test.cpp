// Problema C: todas as sequências com N <= 6 contra a busca direta, e
// casos com N = 3 * 10^5.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    for (int n = 2; n <= 6; n++) {
        int total = 1;
        for (int i = 0; i < n; i++) total *= n;
        for (int e = 0; e < total; e++) {
            vector<int> c(n);
            for (int i = 0, x = e; i < n; i++, x /= n) c[i] = x % n + 1;
            if (count(c.begin(), c.end(), c[0]) == n) continue;
            string ent = to_string(n) + "\n", esperado;
            for (int i = 0; i < n; i++) {
                ent += to_string(c[i]) + " ";
                int melhor = n;
                for (int j = 0; j < n; j++)
                    if (c[i] != c[j]) melhor = min(melhor, abs(i - j));
                esperado += to_string(melhor) + (i + 1 < n ? " " : "\n");
            }
            assert(roda(ent + "\n") == esperado);
        }
    }
    // Uma única cor diferente, na posição q.
    const int n = 300000;
    for (int q : {0, n / 2, n - 1}) {
        string ent = to_string(n) + "\n", esperado;
        for (int i = 0; i < n; i++) {
            ent += i == q ? "2 " : "1 ";
            int d = abs(i - q);
            if (i == q) d = 1;
            esperado += to_string(d) + (i + 1 < n ? " " : "\n");
        }
        assert(roda(ent + "\n") == esperado);
    }
}
