// Contra a corrida simulada para cada chegada.
#include "scripts/teste_solucao.hpp"
#include "final2024-g.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 1000; rep++) {
        int n = al(2, 9);
        vector<vi> d(n, vi(n, 1e6));
        vi grau(n, 0);
        string e = lin(vi{n}), r;
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (int i = 1; i < n; i++) {
            int p = rep % 2 ? al(0, i - 1) : max(0, i - al(1, 2)), l = al(1, 3);
            d[i][p] = d[p][i] = l, grau[i]++, grau[p]++;
            e += lin(vi{i + 1, p + 1, l});
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        e += lin(vi{n * (int)count(all(grau), 1)});
        for (int s = 0; s < n; s++)
            for (int t = 0; t < n; t++) {
                if (grau[s] != 1) continue;
                int c = 0;
                for (int v = 0; v < n; v++) {      // quem chega antes em v?
                    pii m = {1e9, 0};
                    for (int f = 0; f < n; f++)
                        if (grau[f] == 1 && d[f][v] + d[v][t] == d[f][t])
                            m = min(m, pii(d[f][v], f));
                    c += m.second == s;
                }
                e += lin(vi{s + 1, t + 1}), r += to_string(c) + "\n";
            }
        assert(roda(e) == r);
    }
}
