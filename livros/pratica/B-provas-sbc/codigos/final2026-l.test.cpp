// Contra as distâncias entre todos os pares.
#include "scripts/teste_solucao.hpp"
#include "final2026-l.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 3000; rep++) {
        int n = rng() % 9 + 2;
        vector<vi> d(n, vi(n, 100));
        vi w(n, 0);
        w[rng() % n] = 1;
        for (int& x : w) if (rng() % 3 == 0) x = 1;
        if (count(all(w), 1) < 2) continue;
        string e = to_string(n) + "\n";
        for (int x : w) e += to_string(x) + " ";
        vi rot(n);
        iota(all(rot), 1);
        shuffle(all(rot), rng);
        for (int i = 1; i < n; i++) {
            int p = rng() % i, a = rot[i] - 1, b = rot[p] - 1;
            d[a][b] = d[b][a] = 1;
            e += "\n" + to_string(a + 1) + " " + to_string(b + 1);
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        map<int, int> c;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++) if (w[i] && w[j]) c[d[i][j]]++;
        assert(roda(e) == to_string(c.begin()->first) + " " +
                          to_string(c.begin()->second) + "\n");
    }
}
