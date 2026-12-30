#include "flood-fill.cpp"
int main() {
    FloodFill e = regioes_iguais({"aab", "abb", "cca"});        // texto
    assert(sz(e.tam) == 4 && (e.tam == vi{3, 3, 2, 1}));
    // exemplos da prova de 2022 (Cortes a Laser)
    assert(maior_regiao_fechada({{2, 1}, {7, 1}, {7, 4}, {3, 4}, {3, 2}, {5, 2},
                                 {5, 6}, {2, 6}}, 8) == 17);
    assert(maior_regiao_fechada({{1, 1}, {8, 1}, {8, 6}, {6, 6}, {6, 2}, {2, 2}, {2, 4},
                                 {7, 4}, {7, 5}, {3, 5}, {3, 3}, {4, 3}, {4, 6}, {1, 6}}, 9) == 21);
    mt19937 rng(8);
    for (int t = 0; t < 3000; t++) {                 // contra fecho transitivo
        int n = rng() % 4 + 1, m = rng() % 4 + 1;
        vector<string> g(n, string(m, 'a'));
        for (auto& s : g) for (char& c : s) c += rng() % 2;
        FloodFill f = regioes_iguais(g);
        int N = n * m;
        vector<vector<bool>> r(N, vector<bool>(N));
        for (int a = 0; a < N; a++) for (int b = 0; b < N; b++)
            r[a][b] = a == b || (abs(a / m - b / m) + abs(a % m - b % m) == 1
                                 && g[a / m][a % m] == g[b / m][b % m]);
        for (int k = 0; k < N; k++) for (int a = 0; a < N; a++) for (int b = 0; b < N; b++)
            if (r[a][k] && r[k][b]) r[a][b] = true;
        for (int a = 0; a < N; a++) {
            int ia = f.id[a / m][a % m];
            assert(f.tam[ia] == count(all(r[a]), true));
            for (int b = 0; b < N; b++) assert((ia == f.id[b / m][b % m]) == r[a][b]);
        }
    }
}
