// Verifica o caminho impresso e compara a existência com uma busca em
// (célula, instante), que permite revisitar células.
#include "scripts/teste_solucao.hpp"
#include "cses-1194.cpp"
#undef main

int main() {
    mt19937 rng(1194);
    for (int t = 0; t < 4000; t++) {
        int n = rng() % 5 + 1, m = rng() % 5 + 1;
        vector<string> g(n, string(m, '.'));
        for (auto& s : g)
            for (char& c : s) {
                int r = rng() % 10;
                c = r < 3 ? '#' : r < 4 ? 'M' : '.';
            }
        int al = rng() % n, ac = rng() % m;
        g[al][ac] = 'A';
        string in = to_string(n) + " " + to_string(m) + "\n";
        for (auto& s : g) in += s + "\n";
        // monstros: instante mais cedo em cada célula (BFS simples)
        vector<vi> dm(n, vi(m, INT_MAX));
        queue<pii> q;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (g[i][j] == 'M') dm[i][j] = 0, q.push({i, j});
        while (!q.empty()) {
            auto [l, c] = q.front();
            q.pop();
            for (int k = 0; k < 4; k++) {
                int x = l + DL[k], y = c + DC[k];
                if (x < 0 || x >= n || y < 0 || y >= m || g[x][y] == '#')
                    continue;
                if (dm[x][y] == INT_MAX) dm[x][y] = dm[l][c] + 1, q.push({x, y});
            }
        }
        auto borda = [&](int i, int j) {
            return i == 0 || j == 0 || i == n - 1 || j == m - 1;
        };
        // força bruta: estados (célula, instante) até n*m passos
        bool existe = false;
        set<pii> atual = {{al, ac}};
        for (int s = 0; s <= n * m && !existe && !atual.empty(); s++) {
            set<pii> prox;
            for (auto [l, c] : atual) {
                if (borda(l, c)) existe = true;
                for (int k = 0; k < 4; k++) {
                    int x = l + DL[k], y = c + DC[k];
                    if (x < 0 || x >= n || y < 0 || y >= m || g[x][y] == '#')
                        continue;
                    if (dm[x][y] > s + 1) prox.insert({x, y});
                }
            }
            atual = prox;
        }
        istringstream out(roda(in));
        string r;
        out >> r;
        assert(r == (existe ? "YES" : "NO"));
        if (!existe) continue;
        int len;
        string cam;
        out >> len;
        if (len > 0) out >> cam;
        assert(sz(cam) == len && len <= n * m);
        int l = al, c = ac;
        for (int s = 0; s < len; s++) {
            int k = string(DIR).find(cam[s]);
            l += DL[k], c += DC[k];
            assert(l >= 0 && l < n && c >= 0 && c < m && g[l][c] != '#');
            assert(dm[l][c] > s + 1);
        }
        assert(borda(l, c));
    }
    {   // texto: no caminho RRDDR, os monstros chegam sempre 1 depois
        vector<string> g = {"########", "#M..A..#", "#.#.M#.#", "#M#..#..",
                            "#.######"};
        vector<vi> dm(5, vi(8, INT_MAX));
        queue<pii> q;
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 8; j++)
                if (g[i][j] == 'M') dm[i][j] = 0, q.push({i, j});
        while (!q.empty()) {
            auto [l, c] = q.front();
            q.pop();
            for (int k = 0; k < 4; k++) {
                int x = l + DL[k], y = c + DC[k];
                if (x >= 0 && x < 5 && y >= 0 && y < 8 && g[x][y] != '#' &&
                    dm[x][y] == INT_MAX)
                    dm[x][y] = dm[l][c] + 1, q.push({x, y});
            }
        }
        assert(dm[1][5] == 2 && dm[1][6] == 3 && dm[2][6] == 4);
        assert(dm[3][6] == 5 && dm[3][7] == 6);
    }
    string ex = roda("5 8\n########\n#M..A..#\n#.#.M#.#\n#M#..#..\n#.######\n");
    assert(ex == "YES\n5\nRRDDR\n");
}
