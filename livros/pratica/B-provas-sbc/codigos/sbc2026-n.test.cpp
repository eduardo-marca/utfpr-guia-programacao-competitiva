// Confere as três regras em árvores sorteadas.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-n.cpp"
#undef main

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 1000; rep++) {
        int n = al(2, 9);
        string e = to_string(n) + "\n";
        vector<vi> d(n, vi(n, 99));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (int i = 1; i < n; i++) {
            int p = al(0, i - 1);
            d[i][p] = d[p][i] = 1;
            e += to_string(i + 1) + " " + to_string(p + 1) + "\n";
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        istringstream in(roda(e));
        int k;
        in >> k;
        assert(0 <= k && k <= 2 * n);
        vi tem(n, 0);                              // máscara de chaves
        for (int& t : tem) {
            int q, x;
            in >> q;
            while (q--) {
                in >> x;
                assert(1 <= x && x <= k && !(t >> x & 1));
                t |= 1 << x;
            }
        }
        for (int u = 0; u < n; u++)
            for (int w = 0; w < n; w++)
                for (int v = 0; v < n; v++) {
                    int c = tem[u] & tem[w];
                    bool no_caminho = d[u][v] + d[v][w] == d[u][w];
                    assert(((c & tem[v]) == c) == no_caminho);
                }
    }
}
