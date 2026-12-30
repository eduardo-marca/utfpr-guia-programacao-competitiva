// Contra Floyd-Warshall sem cada rua.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-d.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62813);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(2, 7), m = 0;
        vector<vi> w(n, vi(n, 1e8));
        string e, r;
        vector<pii> ruas;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (al(0, 2)) {
                    w[i][j] = w[j][i] = al(1, 9), m++;
                    ruas.push_back({i, j});
                    e += lin(vi{j + 1, i + 1, w[i][j]});
                }
        if (!m) continue;
        for (auto [a, b] : ruas) {
            auto d = w;
            d[a][b] = d[b][a] = 1e8;
            for (int k = 0; k < n; k++)
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < n; j++)
                        if (i != j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            r += to_string(d[a][b] < 1e8 ? d[a][b] : -1) + "\n";
        }
        assert(roda(lin(vi{n, m}) + e) == r);
    }
}
