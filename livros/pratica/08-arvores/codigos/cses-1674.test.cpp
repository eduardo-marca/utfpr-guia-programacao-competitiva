// Compara com subir pelos chefes de cada funcionário.
#include "scripts/teste_solucao.hpp"
#include "cses-1674.cpp"
#undef main

int main() {
    assert(roda("5\n1 1 2 3\n") == "4 1 1 0 0\n");
    mt19937 rng(1674);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 12 + 1;
        // árvore com raiz 1 e rótulos embaralhados (chefe pode ser maior)
        vi rot(n);
        iota(all(rot), 1);
        shuffle(rot.begin() + 1, rot.end(), rng);
        vi chefe(n + 1, 0);
        for (int i = 1; i < n; i++) chefe[rot[i]] = rot[rng() % i];
        string in = to_string(n) + "\n";
        for (int v = 2; v <= n; v++) in += to_string(chefe[v]) + " ";
        vi c(n + 1, 0);
        for (int v = 2; v <= n; v++)
            for (int u = chefe[v]; u; u = chefe[u]) c[u]++;
        string esp;
        for (int v = 1; v <= n; v++) esp += to_string(c[v]) + (v == n ? "\n" : " ");
        assert(roda(in + "\n") == esp);
    }
}
