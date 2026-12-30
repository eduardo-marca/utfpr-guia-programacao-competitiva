// Contra as distâncias entre todos os pares.
#include "scripts/teste_solucao.hpp"
#include "final2023-j.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 2000; rep++) {
        int n = rng() % 12 + 1;
        vector<vi> d(n, vi(n, 100));
        string e = to_string(n), r;
        vi rot(n);
        iota(all(rot), 0);
        shuffle(all(rot), rng);
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (int i = 1; i < n; i++) {
            int a = rot[i], b = rot[i - 1 - rng() % min(i, 1 + rep % 4)];
            d[a][b] = d[b][a] = 1;
            e += "\n" + to_string(a + 1) + " " + to_string(b + 1);
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        for (int i = 0; i < n; i++) {
            int m = i;
            for (int j = i + 1; j < n; j++)
                if (m == i || d[i][j] < d[i][m]) m = j;
            r += to_string(m + 1) + (i < n - 1 ? " " : "\n");
        }
        assert(roda(e) == r);
    }
}
