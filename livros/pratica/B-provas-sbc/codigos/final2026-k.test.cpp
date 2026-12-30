// Contra todas as configurações em rios pequenos.
#include "scripts/teste_solucao.hpp"
#include "final2026-k.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 400; rep++) {
        int n = rng() % 4 + 1;
        vector<string> g(4, string(n + 2, '.'));
        vector<pii> livre;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < n + 2; j++) {
                bool rio = (i == 1 || i == 2) && j >= 1 && j <= n;
                if (!rio) g[i][j] = ".#"[rng() % 2];
                else if (sz(livre) < 6 && rng() % 5) {
                    g[i][j] = '?', livre.push_back({i, j});
                } else g[i][j] = "<>^v"[rng() % 4];
            }
        string e = to_string(n) + "\n", s;
        for (auto& l : g) e += l + "\n";
        vi c(2 * n + 1, 0);
        for (int m = 0; m < 1 << (2 * sz(livre)); m++) {
            for (int t = 0; t < sz(livre); t++)
                g[livre[t].first][livre[t].second] = "<>^v"[m >> (2 * t) & 3];
            int seguras = 0;
            for (int i = 1; i <= 2; i++)
                for (int j = 1; j <= n; j++) {
                    int a = i, b = j;
                    for (int p = 0; p <= 2 * n; p++) {
                        char d = g[a][b];
                        if (d == '<') b--;
                        else if (d == '>') b++;
                        else if (d == '^') a--;
                        else if (d == 'v') a++;
                    }
                    seguras += g[a][b] == '.';
                }
            c[seguras]++;
        }
        for (int i = 0; i <= 2 * n; i++)
            s += to_string(c[i]) + (i < 2 * n ? " " : "\n");
        assert(roda(e) == s);
    }
}
