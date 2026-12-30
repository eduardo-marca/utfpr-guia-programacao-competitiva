// Problema F: todas as grades com até 12 casas e grades aleatórias de até
// 7 x 7, contra o conjunto de resultados de todos os retângulos; e grades
// todas brancas com H * W perto de 2 * 10^5.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

string entrada(const vector<string>& g) {
    string ent = to_string(g.size()) + " " + to_string(g[0].size()) + "\n";
    for (const string& linha : g) ent += linha + "\n";
    return ent;
}

void testa(const vector<string>& g) {
    int h = g.size(), w = g[0].size();
    set<vector<string>> res = {g};
    for (int a = 0; a < h; a++)
        for (int b = a; b < h; b++)
            for (int c = 0; c < w; c++)
                for (int d = c; d < w; d++) {
                    vector<string> x = g;
                    for (int i = a; i <= b; i++)
                        for (int j = c; j <= d; j++) x[i][j] = '#';
                    res.insert(x);
                }
    assert(roda(entrada(g)) == to_string(res.size()) + "\n");
}

int main() {
    for (int h = 1; h <= 12; h++)
        for (int w = 1; h * w <= 12; w++)
            for (int m = 0; m < 1 << (h * w); m++) {
                vector<string> g(h, string(w, '.'));
                for (int i = 0; i < h * w; i++)
                    if (m >> i & 1) g[i / w][i % w] = '#';
                testa(g);
            }
    mt19937 rng(1);
    for (int caso = 0; caso < 1500; caso++) {
        int pretas = rng() % 11;
        vector<string> g(1 + rng() % 7, string(1 + rng() % 7, '.'));
        for (string& linha : g)
            for (char& c : linha)
                if ((int)(rng() % 10) < pretas) c = '#';
        testa(g);
    }
    // Tudo branco: cada retângulo dá um resultado diferente.
    for (auto [h, w] : vector<pair<int, int>>{
             {447, 447}, {1, 200000}, {200000, 1}, {400, 500}}) {
        long long r = (long long)h * (h + 1) / 2 * ((long long)w * (w + 1) / 2);
        assert(roda(entrada(vector<string>(h, string(w, '.')))) ==
               to_string(r + 1) + "\n");
    }
}
