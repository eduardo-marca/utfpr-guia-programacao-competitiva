#include "reducao-transitiva.cpp"
int main() {
    mt19937 rng(25);
    auto fecho = [](int n, const vector<pii>& e) {
        vector<vi> r(n, vi(n, 0));
        for (auto [a, b] : e) r[a][b] = 1;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            r[i][j] |= r[i][k] && r[k][j];
        return r;
    };
    {   // figura do texto
        auto r = reducao_transitiva<8>({{1, 2, 3}, {3}, {3, 4}, {4}, {}});
        sort(all(r));
        assert((r == vector<pii>{{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}}));
    }
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 9 + 1, p = rng() % 4 + 1;
        vi perm(n);
        iota(all(perm), 0), shuffle(all(perm), rng);
        vector<vi> adj(n);
        vector<pii> e;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
            if ((int)(rng() % 5) < p) {
                adj[perm[i]].push_back(perm[j]), e.push_back({perm[i], perm[j]});
                if (rng() % 5 == 0) adj[perm[i]].push_back(perm[j]);
            }
        auto r = reducao_transitiva<16>(adj);
        auto f = fecho(n, e);
        assert(f == fecho(n, r));
        // as obrigatórias: alcança e não há ninguém no meio
        int k = 0;
        for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (f[a][b]) {
            bool meio = false;
            for (int c = 0; c < n; c++) meio |= f[a][c] && f[c][b];
            k += !meio;
        }
        assert(sz(r) == k);
    }
}
