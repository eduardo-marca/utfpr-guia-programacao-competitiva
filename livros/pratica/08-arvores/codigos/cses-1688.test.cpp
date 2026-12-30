// Compara com marcar os ancestrais de a e subir a partir de b.
#include "scripts/teste_solucao.hpp"
#include "cses-1688.cpp"
#undef main

int main() {
    assert(roda("5 3\n1 1 3 3\n4 5\n2 5\n1 4\n") == "3\n1\n1\n");
    mt19937 rng(1688);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 12 + 1, q = rng() % 8 + 1;
        vi rot(n);
        iota(all(rot), 1);
        shuffle(rot.begin() + 1, rot.end(), rng);
        vi chefe(n + 1, 0);
        for (int i = 1; i < n; i++) chefe[rot[i]] = rot[rng() % i];
        string in = to_string(n) + " " + to_string(q) + "\n", esp;
        for (int v = 2; v <= n; v++) in += to_string(chefe[v]) + " ";
        in += "\n";
        while (q--) {
            int a = rng() % n + 1, b = rng() % n + 1;
            in += to_string(a) + " " + to_string(b) + "\n";
            set<int> anc;
            for (int u = a; u; u = chefe[u]) anc.insert(u);
            int u = b;
            while (!anc.count(u)) u = chefe[u];
            esp += to_string(u) + "\n";
        }
        assert(roda(in) == esp);
    }
}
