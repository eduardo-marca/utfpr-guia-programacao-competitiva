// Contra a distância de edição calculada pela DP clássica.
#include "scripts/teste_solucao.hpp"
#include "final2024-c.cpp"
#undef main

int edicao(const string& a, const string& b) {
    vector<vi> d(sz(a) + 1, vi(sz(b) + 1, 0));
    for (int i = 0; i <= sz(a); i++)
        for (int j = 0; j <= sz(b); j++) {
            if (!i || !j) { d[i][j] = i + j; continue; }
            d[i][j] = min({d[i - 1][j] + 1, d[i][j - 1] + 1,
                           d[i - 1][j - 1] + (a[i - 1] != b[j - 1])});
        }
    return d[sz(a)][sz(b)];
}

int main() {
    // números citados no texto
    assert(edicao("BGR", "RRRBB") == 4 && edicao("RBB", "RRBB") == 1);
    mt19937 rng(2024);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 4000; rep++) {
        int n = al(1, 14), r = al(1, 8), b = al(1, 8);
        string s, letras = rep % 3 ? "RB" : "RBG";
        for (int i = 0; i < n; i++) s += letras[al(0, sz(letras) - 1)];
        string ent = to_string(r) + " " + to_string(b) + "\n" + s + "\n"
                   + to_string(n * (n + 1) / 2) + "\n", esp;
        for (int l = 1; l <= n; l++)
            for (int u = l; u <= n; u++) {
                ent += to_string(l) + " " + to_string(u) + "\n";
                esp += to_string(edicao(s.substr(l - 1, u - l + 1),
                                        string(r, 'R') + string(b, 'B'))) + "\n";
            }
        assert(roda(ent) == esp);
    }
}
